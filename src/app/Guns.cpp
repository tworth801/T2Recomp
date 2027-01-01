#include "Guns.hpp"
#include "lang.hpp"
#include <cmath>
namespace t2 {
// A Wii remote that nobody set up: the middle part of what its camera sees covers the window. Setting it up makes it exact.
static GunBind WiiDefault(){ GunBind b; b.id="wii"; b.ax=0;b.ay=1;b.x0=0.2f;b.x1=0.8f;b.y0=0.2f;b.y1=0.8f; b.fire=Wiimotes::B;b.bomb=Wiimotes::A;b.start=Wiimotes::Plus;b.coin=Wiimotes::Minus; return b; }

void Guns::Update(double now,const InputConfig& c){
	wii_.Enable(c.wii); wii_.Scan(now);
	const bool want=player_>=0||std::ranges::any_of(c.guns,[](auto& g){return g.Set()&&g.id!="wii";});
	if(now>=next_||(player_>=0&&dev_.empty())){ next_=now+0.5; int n=0; SDL_JoystickID* ids=want?SDL_GetJoysticks(&n):nullptr;
		std::erase_if(dev_,[&](Dev& d){ if(!d.j)return false; for(int i=0;i<n;i++)if(ids[i]==d.id&&SDL_JoystickConnected(d.j))return false; SDL_CloseJoystick(d.j); return true; });
		for(int i=0;i<n;i++){ if(std::ranges::any_of(dev_,[&](auto& d){return d.j&&d.id==ids[i];}))continue; Dev d; if(!(d.j=SDL_OpenJoystick(ids[i])))continue; d.id=ids[i]; char g[64]; SDL_GUIDToString(SDL_GetJoystickGUID(d.j),g,64); const char *p=SDL_GetJoystickPath(d.j),*nm=SDL_GetJoystickName(d.j);
			d.guid=g;d.path=p?p:"";d.name=nm?nm:"joystick"; SDL_Log("joystick: %s, %d axes, %d buttons",d.name.c_str(),SDL_GetNumJoystickAxes(d.j),SDL_GetNumJoystickButtons(d.j)); dev_.push_back(std::move(d)); }
		SDL_free(ids); }
	std::erase_if(dev_,[](auto& d){return !d.j;}); const auto wm=wii_.Get(); uint32_t held=0; wiiCount_=int(wm.size());   // the remotes are listed anew every frame
	static std::vector<std::vector<int>> wasDown,wasBlocked; wasDown.resize(wm.size());wasBlocked.resize(wm.size());
	auto edge=[](Dev& d,const std::vector<int>& before){ d.hit.clear(); for(int b:d.down)if(!Has(before,b))d.hit.push_back(b); std::erase_if(d.blocked,[&](int b){return !Has(d.down,b);}); };
	for(auto& d:dev_){ auto before=std::move(d.down); d.down.clear(); d.ax.resize(size_t(std::max(0,SDL_GetNumJoystickAxes(d.j)))); for(size_t a=0;a<d.ax.size();a++)d.ax[a]=std::max(-1.f,SDL_GetJoystickAxis(d.j,int(a))/32767.f);
		for(int b=0;b<SDL_GetNumJoystickButtons(d.j);b++)if(SDL_GetJoystickButton(d.j,b))d.down.push_back(b); for(int h=0;h<SDL_GetNumJoystickHats(d.j);h++){const int v=SDL_GetJoystickHat(d.j,h);for(int k=0;k<4;k++)if(v>>k&1)d.down.push_back(1000+h*4+k);} edge(d,before); }
	for(size_t i=0;i<wm.size();i++){ Dev d; d.wii=int(i);d.guid="wii";d.path=std::to_string(i+1);d.name=tr("Wii remote ","Wii-afstandsbediening ")+d.path;d.ax={wm[i].x,wm[i].y};d.seen=wm[i].seen;d.blocked=wasBlocked[i]; for(int b=0;b<16;b++)if(wm[i].buttons>>b&1)d.down.push_back(b); edge(d,wasDown[i]); wasDown[i]=d.down; wasBlocked[i]=d.blocked; held|=wm[i].buttons; dev_.push_back(std::move(d)); }
	wiiHit_=held&~wiiHeld_; wiiHeld_=held;
	// Who has what: first the exact device, then one of the same kind (another USB port), then remotes that nobody set up.
	which_={-1,-1}; std::array<GunBind,2> b=c.guns; auto free=[&](int i){return which_[0]!=i&&which_[1]!=i;};
	for(int pass=0;pass<2;pass++)for(size_t p=0;p<2;p++)if(which_[p]<0&&b[p].Set())for(size_t i=0;i<dev_.size();i++)if(free(int(i))&&dev_[i].guid==b[p].id&&(pass||dev_[i].path==b[p].path)){which_[p]=int(i);break;}
	for(size_t p=0;p<2;p++)if(which_[p]<0&&!b[p].Set())for(size_t i=0;i<dev_.size();i++)if(dev_[i].wii>=0&&free(int(i))){which_[p]=int(i);b[p]=WiiDefault();break;}
	for(size_t p=0;p<2;p++){ Out o; taken_[p]=0; if(which_[p]>=0){ const Dev& d=dev_[size_t(which_[p])]; const GunBind& g=b[p]; const size_t m=size_t(std::max(g.ax,g.ay));
			if(m<d.ax.size()){ auto at=[&](int k){return k>=0&&Has(d.down,k)&&!Has(d.blocked,k);}; o.on=true;o.name=d.name;o.fire=at(g.fire);o.bomb=at(g.bomb);o.start=at(g.start);o.coin=at(g.coin);taken_[p]=d.j?d.id:0;
				const float rx=d.ax[size_t(g.ax)],ry=d.ax[size_t(g.ay)]; o.x=std::clamp((rx-g.x0)/(g.x1-g.x0),0.f,1.f);o.y=std::clamp((ry-g.y0)/(g.y1-g.y0),0.f,1.f);
				if(d.seen&&std::hypot(o.x-last_[p][0],o.y-last_[p][1])>0.0015f){o.moved=true;last_[p]={o.x,o.y};} } } out_[p]=std::move(o); }
}
void Guns::Block(){ for(auto& d:dev_)d.blocked=d.down; }
void Guns::Kick(int p){ const int i=which_[size_t(p)]; if(i<0||size_t(i)>=dev_.size())return; auto& d=dev_[size_t(i)]; if(d.j)SDL_RumbleJoystick(d.j,0x5000,0x9000,80); else wii_.Rumble(d.wii); }

bool Guns::Next(InputConfig& c){
	if(++step_<=AskCoin)return false; c.guns[size_t(player_)]=made_; auto& other=c.guns[size_t(1-player_)]; if(other.id==made_.id&&other.path==made_.path)other={};   // it can only be in one place
	last_[size_t(player_)]={-9,-9}; player_=-1; Block(); return true;
}
bool Guns::Setup(InputConfig& c){
	if(player_<0)return false;
	for(auto& d:dev_){ const std::string key=d.guid+d.path; if(!key_.empty()&&key!=key_)continue;
		for(int b:d.hit){ if(Has(d.blocked,b))continue;
			if(step_==TopLeft){ if(d.ax.size()<2||!d.seen)continue; key_=key;made_={};made_.id=d.guid;made_.path=d.path;made_.name=d.name;made_.fire=b;shot_[0]=d.ax;step_++;problem_=0;return false; }
			if(step_<=BottomRight){ if(b!=made_.fire||!d.seen)continue; auto& from=shot_[size_t(step_-1)]; int best=-1; float most=0;
				for(size_t a=0;a<d.ax.size()&&a<from.size();a++){const float v=std::abs(d.ax[a]-from[a]);if(v>most&&!(step_==BottomRight&&int(a)==made_.ax)){most=v;best=int(a);}}
				if(most<0.15f){problem_=1;return false;} problem_=0; const float u=from[size_t(best)],v=d.ax[size_t(best)],k=(v-u)/(Hi-Lo); shot_[size_t(step_)]=d.ax;
				if(step_==TopRight){made_.ax=best;made_.x0=u-k*Lo;made_.x1=v+k*Lo;}else{made_.ay=best;made_.y0=u-k*Lo;made_.y1=v+k*Lo;} step_++;return false; }
			if(b==made_.fire||b==made_.bomb||b==made_.start)return Next(c);              // the trigger again = no button for this
			(step_==AskBomb?made_.bomb:step_==AskStart?made_.start:made_.coin)=b; return Next(c); } }
	return false;
}
}
