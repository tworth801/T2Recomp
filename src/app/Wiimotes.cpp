#include "Wiimotes.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <deque>
namespace t2 {
bool WiiPointer::Feed(const uint8_t* d){
	struct P{float x,y;}; std::vector<P> p;
	for(int i=0;i<4;i++,d+=3){ if(d[0]==0xff&&d[1]==0xff)continue; const int x=d[0]|(d[2]&0x30)<<4,y=d[1]|(d[2]&0xc0)<<2; if(y>=768)continue; p.push_back({float(1023-x),float(y)}); }   // the camera looks back at the player: left and right swap
	if(p.empty())return false; float cx,cy;
	if(p.size()>1){ auto [a,b]=std::ranges::minmax_element(p,{},&P::x); cx=(a->x+b->x)/2;cy=(a->y+b->y)/2;hx_=(b->x-a->x)/2;hy_=(b->y-a->y)/2;pair_=true; }
	else { cx=p[0].x;cy=p[0].y; if(pair_){ // one light left: the one closest to where it was last
			const float s=std::hypot(x0_-hx_-cx,y0_-hy_-cy)<std::hypot(x0_+hx_-cx,y0_+hy_-cy)?1.f:-1.f; cx+=s*hx_;cy+=s*hy_; } }
	x0_=cx;y0_=cy; const float m=std::hypot(hx_,hy_),c=m>1?hx_/m:1,s=m>1?hy_/m:0,dx=cx-511.5f,dy=cy-383.5f;   // undo a tilted hand
	x=std::clamp((dx*c+dy*s)/1023+0.5f,0.f,1.f); y=std::clamp((dy*c-dx*s)/767+0.5f,0.f,1.f); return true;
}
struct Wiimotes::Remote {
	SDL_hid_device* h=nullptr; std::string path; State s; WiiPointer ptr; std::deque<std::vector<uint8_t>> send; double nextSend=0,lastIn=-1,retry=0,rumbleUntil=0; bool rumbling=false; std::atomic<bool> wantRumble{false}; int led=0;
	~Remote(){ if(h)SDL_hid_close(h); }
	void Poke(uint32_t reg,std::vector<uint8_t> v){ std::vector<uint8_t> o(22); o[0]=0x16;o[1]=0x04;o[2]=uint8_t(reg>>16);o[3]=uint8_t(reg>>8);o[4]=uint8_t(reg);o[5]=uint8_t(v.size());std::ranges::copy(v,o.begin()+6);send.push_back(o); }
	void Init(){ send.clear(); send.push_back({0x11,uint8_t(0x10<<led)}); send.push_back({0x13,0x04}); send.push_back({0x1a,0x04}); Poke(0xb00030,{0x08}); Poke(0xb00000,{0x02,0,0,0x71,0x01,0,0xaa,0,0x64}); Poke(0xb0001a,{0x63,0x03}); Poke(0xb00033,{0x03}); Poke(0xb00030,{0x08}); send.push_back({0x12,0x04,0x33}); }
	void Write(std::vector<uint8_t> o){ if(rumbling)o[1]|=1; SDL_hid_write(h,o.data(),o.size()); }
};
void Wiimotes::Enable(bool on){
	if(on==on_)return; on_=on;
	if(on){ SDL_hid_init(); change_=0; next_=0; th_=std::jthread([this](std::stop_token s){Run(s);}); }
	else { th_.request_stop(); th_.join(); all_.clear(); SDL_hid_exit(); }
}
void Wiimotes::Scan(double now){
	if(!on_||now<next_)return; next_=now+2; const uint32_t c=SDL_hid_device_change_count(); if(c&&c==change_)return; change_=c;
	SDL_hid_device_info* list=SDL_hid_enumerate(0x057e,0); std::scoped_lock l(mx_);
	std::erase_if(all_,[&](auto& r){ for(auto* d=list;d;d=d->next)if(r->path==d->path)return false; return true; });
	for(auto* d=list;d;d=d->next){ if((d->product_id!=0x0306&&d->product_id!=0x0330)||std::ranges::any_of(all_,[&](auto& r){return r->path==d->path;}))continue;
		auto r=std::make_shared<Remote>(); r->path=d->path; if(!(r->h=SDL_hid_open_path(d->path)))continue; SDL_hid_set_nonblocking(r->h,1); r->led=int(all_.size())&3; r->Init(); all_.push_back(r); SDL_Log("Wii remote found: product %04x",d->product_id); }
	SDL_hid_free_enumeration(list);
}
std::vector<Wiimotes::State> Wiimotes::Get(){ std::scoped_lock l(mx_); std::vector<State> v; for(auto& r:all_)if(r->s.live)v.push_back(r->s); return v; }
void Wiimotes::Rumble(int i){ std::scoped_lock l(mx_); for(auto& r:all_)if(r->s.live&&i--==0)r->wantRumble=true; }
void Wiimotes::Run(std::stop_token st){
	while(!st.stop_requested()){
		std::vector<std::shared_ptr<Remote>> v; { std::scoped_lock l(mx_); v=all_; } const double now=double(SDL_GetTicksNS())*1e-9;
		for(auto& r:v){
			uint8_t b[64]; int n; while((n=SDL_hid_read(r->h,b,sizeof b))>0){
				if(b[0]==0x20){ r->send.push_back({0x12,0x04,0x33}); continue; }              // after plugging something in, the remote waits for this
				if(b[0]!=0x33||n<18)continue; r->lastIn=now; State s; s.live=true; s.buttons=uint32_t(b[1]&0x1f)<<8|(b[2]&0x9f); s.seen=r->ptr.Feed(b+6); s.x=r->ptr.x;s.y=r->ptr.y; std::scoped_lock l(mx_); r->s=s; }
			if(!r->send.empty()&&now>=r->nextSend){ r->Write(r->send.front()); r->send.pop_front(); r->nextSend=now+0.05; if(r->send.empty())r->retry=now+4; }
			if(r->send.empty()&&now-r->lastIn>2){ { std::scoped_lock l(mx_); r->s.live=false; } if(now>=r->retry)r->Init(); }   // an empty place on a DolphinBar, or a remote that fell asleep
			if(r->wantRumble.exchange(false)){ r->rumbleUntil=now+0.07; if(!r->rumbling){r->rumbling=true;r->Write({0x10,0});} }
			if(r->rumbling&&now>r->rumbleUntil){ r->rumbling=false; r->Write({0x10,0}); } }
		SDL_Delay(4); }
}
}
