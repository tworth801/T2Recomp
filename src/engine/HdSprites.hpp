// HdSprites.hpp - which part of a replacement picture belongs to a blit.
//
// The game seldom draws an image in full: at the edge of the screen it leaves out rows or columns, and some images
// (muzzle flashes) are drawn upright and upside down in turn. Upside down means: start at the last row and walk
// back, so with a negative row length. All of those have to end up at the same replacement picture.
#pragma once
#include "yunit.hpp"
#include <algorithm>
#include <cstdlib>
#include <optional>
#include <span>
#include <vector>
namespace t2 {
struct HdImage { uint32_t gfx; int rowbytes,height; auto operator<=>(const HdImage&) const=default; };   // upright: first row, positive row length
struct HdPart { int row,col,rows; };   // row and column in the picture of the blit's first pixel; rows: how many rows of the blit the picture has

// Same row length, and the blit's rows lie on those of the picture. Nothing when they have no row in common.
[[nodiscard]] constexpr std::optional<HdPart> FindPart(const HdImage& p,uint32_t gfx,int w,int h,int rowbytes){
	const int a=std::abs(rowbytes), d=int(gfx)-int(p.gfx); if(a!=p.rowbytes||!a||h<=0||d<-a*h||d>=a*(p.height+h)) return {};
	const int row=d>=0?d/a:-((a-1-d)/a), col=d-row*a; if(col+w>a) return {};
	const int first=rowbytes<0?row-h+1:row, rows=std::min(first+h,p.height)-std::max(first,0); if(rows<=0) return {};
	return HdPart{row,col,rows};
}
// The game keeps the size of every image in its program: width, height, and where it starts (in bits, from 4 MB up).
// Sorted by address. A few entries are other data that happens to look like one; those match no blit.
[[nodiscard]] inline std::vector<HdImage> FindImages(std::span<const uint8_t> program,size_t gfxSize){
	std::vector<HdImage> v; auto at=[&](size_t i){return uint32_t(program[i])|uint32_t(program[i+1])<<8;};
	for(size_t i=0;i+8<=program.size();i+=2){ const int w=int(at(i)),h=int(at(i+2)); const uint32_t s=at(i+4)|at(i+6)<<16; if(w<1||w>512||h<1||h>400||(s&7)||s/8<0x400000) continue;
		const uint32_t g=s/8-0x400000; const int rb=(w+3)&~3; if(size_t(g)+size_t(rb*h)<=gfxSize) v.push_back({g,rb,h}); }
	std::ranges::sort(v); v.erase(std::unique(v.begin(),v.end()),v.end()); return v;
}
[[nodiscard]] inline std::vector<HdImage> FindImages(const RomSet& r,size_t gfxSize){ return FindImages(std::span<const uint8_t>(r.main),gfxSize); }   // SDL redefines the word main on Windows, so main.cpp can not use the other one
// The whole image a blit was taken from. Not in the list: what the blit itself shows, if that is the full width.
[[nodiscard]] inline std::optional<HdImage> WholeImage(std::span<const HdImage> images,const Blit& b){
	const int a=std::abs(int(b.rowbytes)); if(!a||!b.h) return {}; std::optional<HdImage> best;
	auto i=std::ranges::upper_bound(images,b.gfx,{},&HdImage::gfx); while(i!=images.begin()){ --i; if(b.gfx-i->gfx>=512u*400u) break; if(const auto p=FindPart(*i,b.gfx,b.w,b.h,b.rowbytes);p&&p->rows==b.h&&(!best||i->height<best->height)) best=*i; }
	if(best||b.w+3<a) return best;
	return HdImage{b.rowbytes<0?b.gfx-uint32_t(a*(b.h-1)):b.gfx,a,b.h};
}
}
