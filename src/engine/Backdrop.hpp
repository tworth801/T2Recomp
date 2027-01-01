// Backdrop.hpp - how the picture continues beyond the original 400 columns.
//
// Most scenery is built from repeating tiles, but a few layers stop exactly at the 4:3 edge: the horizon
// is only four tiles wide, and every level starts with its first tile at the left edge of the screen.
// Those rows are continued with the same tile at the same pitch, so the pattern simply runs on.
// Nothing is mirrored, because that would show signs and texts backwards. The one exception is a tile that the
// game itself lays down alternately plain and mirrored (field 'back'): that rhythm is then kept.
//
// The table was measured by playing all seven levels and logging where each row ends. A side is only
// listed when the row never ends in view on that side, so a continuation can not pop in or out.
// Addresses are byte offsets in the graphics ROM (revision LA4); no artwork is included here.
#pragma once
#include "yunit.hpp"
#include <cstdlib>
namespace t2 {
enum : uint8_t { High=1, Low=2, Both=3 };           // High x = left on screen (the tube is seen through a mirror)
struct BackdropTile { uint32_t gfx; int16_t rowbytes,height,pitch; uint8_t sides; uint32_t with=0; uint16_t pal=0; int16_t back=0; };   // with: only in scenes that also show this image; pal: only with this palette; back: see above, pitch seen from a mirrored tile
inline constexpr BackdropTile Backdrops[]={
	// battlefield (levels 1 and 3)
	{0x14336c,100,26,100,Both},{0x133704,252,28,251,High},{0x1236c8,252,38,252,High},{0x11ee40,144,13,143,High},{0x112b08,144,4,144,High},
	{0x10d5a4,144,5,144,High},{0x10ce14,144,9,144,High},{0x10c4e0,144,14,144,High},{0x10af74,252,21,252,High},
	// human hideout (level 2)
	{0x17db90,196,15,194,Both},{0x1768dc,176,18,174,High},{0x177cc4,164,19,160,High},{0x16df00,160,28,160,Both},{0x16c9a0,152,36,150,Both},{0x1748e4,120,33,118,Both},
	{0x163c1c,-128,38,128,Both},{0x16579c,128,26,128,Both},{0x16411c,128,45,128,Both},{0x16299c,128,46,128,Both},
	// Skynet: the arrival at the end of level 3 (own palettes, standing still), then level 4
	{0x30ff64,80,12,80,Both,0,0x8000},{0x319634,100,18,97,Both,0,0x8000},{0x30a1f8,252,65,252,Both,0,0x8100},{0x3182e4,128,33,256,Both,0,0x8600},{0x30ef64,128,32,256,Both,0,0x8600},
	{0x30e1f4,80,19,79,Both},{0x30e7e4,80,7,80,Both},{0x30ea14,80,17,80,Both},{0x310324,80,7,80,Both},{0x310554,88,15,88,Both},{0x30ff64,80,12,80,High},{0x30a1f8,252,65,252,Both,0,0,252},{0x319634,100,18,97,Both},
	{0x3182e4,128,33,256,High},{0x30ef64,128,32,256,High},          // two mountain tiles that alternate
	{0x32bd70,32,97,32,Low,0x34b634},{0x32c990,32,20,32,Low,0x34b634,0,28},{0x3f1e28,32,11,32,Low,0x34b634,0,28},   // wall beside the last door, its top edge whole and shot to pieces
	// Cyberdyne (level 5)
	{0x389a50,156,47,156,High},{0x3899b4,156,48,156,High},{0x51250c,156,24,156,High},{0x5125a8,156,23,156,High},{0x513310,-156,24,156,High},
	{0x38948c,132,10,132,High},{0x385dc4,132,12,132,High},{0x3863f4,132,18,132,High},{0x388934,132,22,132,High},{0x38b6f4,132,27,127,High},
	{0x3a2bb8,120,35,118,Low},{0x3a3068,120,25,118,Low},
	{0x37e144,132,18,132,Low,0x3a2bb8},{0x37ea8c,132,22,132,Low,0x3a2bb8},{0x3826f4,132,27,132,Low,0x3a2bb8},   // floor of the last room
	// SWAT van (level 6)
	{0x499bfc,80,32,80,High},{0x49a5ac,-80,32,80,High},{0x4969c8,80,33,78,High},
	// steel mill, last scene (level 7)
	{0x46d8f0,44,18,42,Low,0x489ac8},{0x46d2c0,72,22,96,Low,0x489ac8},
};
// Rows cropped at the top start further into the same tile, hence the range test.
[[nodiscard]] constexpr const BackdropTile* FindBackdrop(const Blit& b){
	for(const auto& t:Backdrops) if(b.rowbytes==t.rowbytes&&(!t.pal||t.pal==b.pal)){ const int d=int(b.gfx)-int(t.gfx), n=std::abs(int(t.rowbytes)); const int lo=t.rowbytes<0?-n*(t.height-1):0, hi=t.rowbytes<0?n:n*t.height; if(d>=lo&&d<hi) return &t; }
	return nullptr;
}
// A scrap of 4x3 pixels at the end of the floor in the last room of level 5. Out of sight at 4:3, but not when the floor runs on.
[[nodiscard]] constexpr bool IsFloorScrap(const Blit& b){ return b.gfx==0x37f5e4&&b.w==4&&b.h==3&&b.x==-2; }
// Artwork that is a single picture and simply stops: its outer edge fades to black instead.
struct SoftEdge { uint32_t gfx; int16_t rowbytes,height; uint8_t sides; };                 // Both = whichever side faces outward
inline constexpr SoftEdge SoftEdges[]={ {0x49abc4,108,147,High},                 // burning Cyberdyne building, start of level 6
	{0x3679c0,88,81,Both},{0x369540,-88,81,Both},{0x310a7c,52,175,Both},{0x3695e8,80,8,Both},{0x369598,80,1,Both} };   // rock beside the lift, level 3
inline constexpr uint32_t FadeHigh=1u<<8, FadeLow=1u<<9; inline constexpr float FadeWidth=28;   // bits in SpriteInstance::cmd
[[nodiscard]] constexpr uint32_t FadeBits(const Blit& b){ for(const auto& e:SoftEdges) if(b.rowbytes==e.rowbytes){ const int d=int(b.gfx)-int(e.gfx),n=std::abs(int(e.rowbytes)); if(d<(e.rowbytes<0?-n*(e.height-1):0)||d>=(e.rowbytes<0?n:n*e.height)) continue;
		return e.sides==Both?(b.x>=200?FadeHigh:FadeLow):e.sides==High?FadeHigh:FadeLow; } return 0; }
// ---- status display: energy and gun power bars are sprites, the score panels are pixels in the CPU layer
inline constexpr uint32_t HudBarsLo=0x7bc8e0, HudBarsHi=0x7bd6b0;
inline constexpr int HudPanelRows=23, HudPanel1=214, HudPanel2=192;           // player 1: x>=214, credits between, player 2: x<192
[[nodiscard]] constexpr bool IsHudBar(const Blit& b){ return b.gfx>=HudBarsLo&&b.gfx<HudBarsHi&&(b.pal==0x100||b.pal==0x200||b.h<=7||b.w<=12); }
} // namespace t2
