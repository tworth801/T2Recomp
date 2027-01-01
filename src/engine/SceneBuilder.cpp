#include "SceneBuilder.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>
namespace t2 {
void SceneBuilder::Push(FramePtr f){ prev_=std::move(cur_); cur_=std::move(f); Match(); FindRowEnds(); }

// Marks the end tiles of rows that must be continued. A tile is an end tile when no other backdrop
// piece carries on where it stops (damaged windows, for example, are other tiles in the same row).
void SceneBuilder::FindRowEnds(){
	const auto&B=cur_->blits; ends_.clear(); struct P{int i;const BackdropTile*t;}; std::vector<P> v; for(int i=0;i<int(B.size());i++) if(auto*t=FindBackdrop(B[size_t(i)])) v.push_back({i,t});
	for(auto&p:v){ const Blit&b=B[size_t(p.i)]; const int x0=b.x,x1=b.x+b.w; uint8_t s=0;
		auto free=[&](int x){ for(auto&q:v){ if(q.i==p.i) continue; const Blit&o=B[size_t(q.i)]; if(o.x<=x&&o.x+o.w>x&&o.y<b.y+b.h&&o.y+o.h>b.y&&(o.pal==b.pal||o.y==b.y)) return false; } return true; };
		if(p.t->with&&std::ranges::none_of(B,[&](const Blit& o){return o.gfx==p.t->with;})) continue;
		if(p.t->pitch>b.w+8){                                   // alternating tiles: continue from the end of the whole row
			int end=x1,start=x0; for(auto&q:v){ const Blit&o=B[size_t(q.i)]; if(o.pal==b.pal&&o.y<b.y+b.h&&o.y+o.h>b.y){ end=std::max<int>(end,o.x+o.w); start=std::min<int>(start,o.x); } }
			if((p.t->sides&High)&&end>=map::PlayfieldW-20&&x0+p.t->pitch>=end-12) s|=High;
			if((p.t->sides&Low)&&start<=24&&x1-p.t->pitch<=start+30) s|=Low;
		} else { if((p.t->sides&High)&&x1>=map::PlayfieldW-20&&free(x1+6)) s|=High; if((p.t->sides&Low)&&x0<=20&&free(x0-6)) s|=Low; }
		if(s) ends_.push_back({p.i,p.t->pitch,p.t->back,s}); }
	// Background colour: the hardware erases every page to one pen. Bright flashes are made by changing that pen,
	// so the extra columns have to use it as well. Pictures made of many pens (title screen) leave them black.
	{ int n=0,k=0; uint16_t pen=0; for(int y=26;y<250;y+=6) for(int x=4;x<396;x+=14){ const uint16_t v=cur_->layer[size_t(y*Frame::MaxW+x)]; if(v&Frame::LayerBelow){ if(!n) pen=v&0xfff; n++; k+=(v&0xfff)==pen; } } backdrop_=n>20&&k*100>=n*97?cur_->pal[pen]:0; }
	// Score panels on screen? Row 21 then holds one solid colour per player. Kept for a few ticks, because the
	// game sometimes redraws a panel in two steps.
	bool seen=false;
	if(cur_->height>HudPanelRows){ auto solid=[&](int a,int z,uint16_t& pen){ const uint16_t* r=&cur_->pix[size_t(21*Frame::MaxW)]; pen=r[a+2]&0xfff; int n=0; for(int x=a;x<z;x++) n+=(r[x]&0xfff)==pen; return n>(z-a)*9/10&&cur_->pal[pen]!=0; }; uint16_t p1=0,p2=0; seen=solid(220,394,p1)&&solid(12,186,p2)&&cur_->pal[p1]!=cur_->pal[p2]; }
	hudHold_=seen?12:std::max(0,hudHold_-1);
}

// The blitter list carries no object identity, so blits are paired: same palette, then same image
// (or nearly the same size for animation steps), nearest position, each previous blit used once.
void SceneBuilder::Match(){
	match_.assign(cur_?cur_->blits.size():0,-1); if(!cur_||!prev_||cur_->number!=prev_->number+1) return;
	const auto &A=prev_->blits,&B=cur_->blits; std::unordered_multimap<uint32_t,int> byPal; byPal.reserve(A.size());
	for(int i=0;i<int(A.size());i++) byPal.emplace(uint32_t(A[i].pal)<<8|(A[i].cmd&31),i);
	std::vector<char> used(A.size());
	for(int pass=0;pass<2;pass++) for(size_t i=0;i<B.size();i++){ if(match_[i]>=0) continue; const Blit&b=B[i]; int best=-1; float bd=pass?16.f*16.f:48.f*48.f;
		auto [lo,hi]=byPal.equal_range(uint32_t(b.pal)<<8|(b.cmd&31));
		for(auto it=lo;it!=hi;++it){ const Blit&a=A[it->second]; if(used[it->second]) continue;
			if(pass==0){ if(a.gfx!=b.gfx||a.w!=b.w||a.h!=b.h) continue; } else if(std::abs(a.w-b.w)*8>b.w||std::abs(a.h-b.h)*8>b.h) continue;
			const float dx=float(b.x-a.x),dy=float(b.y-a.y),d=dx*dx+dy*dy+std::abs(float(it->second)-float(i))*0.01f; if(d<bd){bd=d;best=it->second;} }
		if(best>=0){match_[i]=best;used[best]=1;} }
}
std::span<const SpriteInstance> SceneBuilder::Build(float alpha,const GraphicsConfig& g){
	out_.clear(); if(!cur_) return out_; const auto& B=cur_->blits; const int margin=ExtraColumns(g.aspect); const bool hide=g.crosshair!=Crosshair::GameSprite, hud=margin&&g.hudEdges;
	size_t e=0;
	for(size_t i=0;i<B.size();i++){ const Blit&b=B[i];
		if(hide&&b.gfx>=map::CrosshairGfx&&b.gfx<map::CrosshairGfx+uint32_t(map::CrosshairW*map::CrosshairH)) continue;
		if(margin&&g.edgeFill&&IsFloorScrap(b)) continue;
		float x=b.x,y=b.y; if(g.interpolation&&match_[i]>=0){const Blit&a=prev_->blits[match_[i]];x=Lerp(a.x,b.x,alpha);y=Lerp(a.y,b.y,alpha);}
		if(hud){ if(IsHudBar(b)) x+=b.x>=map::PlayfieldW/2?float(margin):-float(margin);
			else if(hudHold_&&b.y+b.h<=HudPanelRows) x+=b.x>=HudPanel1?float(margin):b.x+b.w<=HudPanel2?-float(margin):0; }   // digits being updated
		auto emit=[&](float at,uint32_t flip=0){ out_.push_back({at,y,float(b.w),float(b.h),b.gfx,b.rowbytes,b.pal,((b.cmd^flip)&31u)|uint32_t(b.color)<<16|FadeBits(b),-1,float(b.w),float(b.h),0.f,0.f}); };
		emit(x); while(e<ends_.size()&&ends_[e].blit<int(i)) e++;
		if(margin&&g.edgeFill&&e<ends_.size()&&ends_[e].blit==int(i)){ const auto&q=ends_[e]; const float p=float(q.pitch);
			// A tile cropped at the far side has lost columns there, never at the end that is continued.
			if(q.sides&High) for(float at=x+float(b.w)-float(std::abs(b.rowbytes))+p;at<float(map::PlayfieldW+margin+4);at+=p){ if(b.w==std::abs(b.rowbytes)) emit(at); else break; }
			if(q.back){ bool m=b.cmd&16; for(float at=x-(m?float(q.back):p);(q.sides&Low)&&b.w==std::abs(b.rowbytes)&&at+float(b.w)>-float(margin);at-=m?float(q.back):p){ m=!m; emit(at,m==bool(b.cmd&16)?0:16); } }
			else if(q.sides&Low)  for(float at=x-p;at+float(b.w)>-float(margin);at-=p){ if(b.w==std::abs(b.rowbytes)) emit(at); else break; } } }
	return out_;
}
}
