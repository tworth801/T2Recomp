// Renderer - Direct3D 12, flip model, tearing/VRR, scRGB and HDR10.
#pragma once
#include "HdSprites.hpp"
#include "SceneBuilder.hpp"
#include <array>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
namespace t2 {
struct CrosshairState { float x=0.5f,y=0.5f; bool visible=false; float muzzle=0; };
struct RenderInput { const Frame* frame; std::span<const SpriteInstance> sprites; const GraphicsConfig* gfx; std::array<CrosshairState,2> cross; float flashGain=1; float time=0; bool frameChanged=true; bool hudEdges=false; uint16_t backdrop=0; };
struct ViewRect { float x,y,w,h; };
[[nodiscard]] ViewRect ComputeView(int outW,int outH,const GraphicsConfig& g);

class Renderer {
public:
	Renderer(void* hwnd,int w,int h,std::span<const uint8_t> gfxRom,std::filesystem::path base,std::filesystem::path data,const std::string& card={});   // card: the one the player prefers, or empty; base: next to the program; data: what the game writes
	~Renderer();
	void Resize(int w,int h);
	void BeginUi();                                    // starts the ImGui frame for this back end
	void Render(const RenderInput& in);
	bool ReloadShaders(std::string& log);              // compiles shaders/*.hlsl with dxcompiler.dll when present
	void ResolveHd(SpriteInstance& s);                 // fills s.hd/uv* when there is a hd/<gfx>_<rowbytes>x<h>.dds with this image
	int  ExportSprites(const Frame& f,std::span<const HdImage> images);   // writes the current sprites as DDS templates, always whole; images: from FindImages
	bool Screenshot(const std::filesystem::path& bmp);
	[[nodiscard]] bool HdrAvailable() const; [[nodiscard]] bool TearingAvailable() const; [[nodiscard]] int HdCount() const; [[nodiscard]] const std::string& AdapterName() const;
	[[nodiscard]] const std::vector<std::string>& Cards() const;   // real graphics cards in this computer
private:
	struct Impl; std::unique_ptr<Impl> d;
};
}
