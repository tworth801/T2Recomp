// SceneBuilder - turns two consecutive game frames into sub-pixel sprite instances.
#pragma once
#include "Backdrop.hpp"
#include "EngineConfig.hpp"
#include "Widescreen.hpp"
#include "yunit.hpp"
#include <memory>
#include <span>
#include <vector>
namespace t2 {
struct SpriteInstance {              // 52 bytes, mirrors struct Sprite in Sprites.hlsl
	float x,y,w,h; uint32_t gfx; int32_t rowbytes; uint32_t pal; uint32_t cmd;   // cmd: bits 0-4 blitter command, bits 16-23 colour
	int32_t hd; float uvw,uvh; float uvx,uvy;   // replacement picture: number, size in game pixels, column and row of the first pixel
};
static_assert(sizeof(SpriteInstance)==52);
using FramePtr=std::shared_ptr<const Frame>;
class SceneBuilder {
public:
	void Push(FramePtr f);                                                   // new simulation tick
	std::span<const SpriteInstance> Build(float alpha,const GraphicsConfig& g);  // any number of times per tick
	[[nodiscard]] bool HudPanels() const { return hudHold_>0; }               // score panels are on screen
	[[nodiscard]] uint16_t BackdropColour() const { return backdrop_; }         // xRGB1555 behind everything
	const Frame* Current() const { return cur_.get(); }
	static constexpr float Lerp(float a,float b,float t){ return a+(b-a)*t; }
private:
	FramePtr prev_,cur_; std::vector<int> match_; struct RowEnd{int blit,pitch,back;uint8_t sides;}; std::vector<RowEnd> ends_; int hudHold_=0; uint16_t backdrop_=0; std::vector<SpriteInstance> out_;
	void Match(); void FindRowEnds();
};
}
