// EngineConfig.hpp - every visual option and cheat, with JSON persistence and presets.
#pragma once
#include "lang.hpp"
#include "MusicSlots.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <fstream>
#include <string>

namespace t2 {

enum class Preset      { Purist1991, UltraModern };
enum class AspectMode  { Arcade4x3, Wide16x9, Ultra21x9 };
enum class SpriteFilter{ Nearest, SharpBilinear, Bicubic };
enum class HdrMode     { Off, ScRgb, Hdr10 };
enum class FlashMode   { Original, Reduced, MuzzleOnly };
enum class Crosshair   { GameSprite, Cross, Dot, Circle, Hidden };

NLOHMANN_JSON_SERIALIZE_ENUM(AspectMode,  {{AspectMode::Arcade4x3,"4:3"},{AspectMode::Wide16x9,"16:9"},{AspectMode::Ultra21x9,"21:9"}})
NLOHMANN_JSON_SERIALIZE_ENUM(SpriteFilter,{{SpriteFilter::Nearest,"nearest"},{SpriteFilter::SharpBilinear,"sharp"},{SpriteFilter::Bicubic,"bicubic"}})
NLOHMANN_JSON_SERIALIZE_ENUM(HdrMode,     {{HdrMode::Off,"off"},{HdrMode::ScRgb,"scrgb"},{HdrMode::Hdr10,"hdr10"}})
NLOHMANN_JSON_SERIALIZE_ENUM(FlashMode,   {{FlashMode::Original,"original"},{FlashMode::Reduced,"reduced"},{FlashMode::MuzzleOnly,"muzzle"}})
NLOHMANN_JSON_SERIALIZE_ENUM(Crosshair,   {{Crosshair::GameSprite,"game"},{Crosshair::Cross,"cross"},{Crosshair::Dot,"dot"},{Crosshair::Circle,"circle"},{Crosshair::Hidden,"hidden"}})

struct GraphicsConfig {
	// --- motion / presentation
	bool  interpolation   = true;     // sub-tick sprite interpolation above 54.7 Hz
	bool  vsync           = true;     // off = ALLOW_TEARING / VRR
	int   fpsLimit        = 0;        // 0 = unlimited
	// --- picture geometry
	AspectMode aspect     = AspectMode::Wide16x9;
	bool  edgeFill        = true;     // continue background rows that end at the original screen edge
	bool  hudEdges        = true;     // widescreen: energy, gun power and score at the edges of the screen
	bool  edgeAim         = true;     // widescreen: aim and hit in the extra columns too (slightly easier game)
	bool  integerScaling  = false;
	bool  bezel           = false;
	// --- sprites
	SpriteFilter filter   = SpriteFilter::Bicubic;
	float renderScale     = 1.0f;     // internal resolution relative to the window
	bool  hdSprites       = true;     // use replacements from the hd/ folder when present
	// --- post-processing
	bool  deband          = true;   float debandStrength = 0.5f;
	bool  grading         = true;   float saturation = 1.08f, contrast = 1.04f, gamma = 1.0f;
	bool  bloom           = true;   float bloomStrength = 0.25f;
	HdrMode hdr           = HdrMode::Off; float hdrBoost = 0.6f, paperWhite = 200.0f, peakNits = 800.0f;
	bool  crt             = false;  float scanlines = 0.45f, mask = 0.3f, curvature = 0.12f, mirrorGlass = 0.0f;
	// --- light gun / comfort
	Crosshair crosshair   = Crosshair::Cross; float crosshairSize = 1.0f;
	FlashMode flash       = FlashMode::Reduced;

	[[nodiscard]] static constexpr GraphicsConfig Make(Preset p) {
		GraphicsConfig g{};
		if (p == Preset::Purist1991) {
			g.interpolation=false; g.aspect=AspectMode::Arcade4x3; g.edgeFill=false; g.edgeAim=false; g.hudEdges=false; g.filter=SpriteFilter::Nearest; g.hdSprites=false;
			g.deband=g.grading=g.bloom=g.crt=g.bezel=false; g.hdr=HdrMode::Off; g.crosshair=Crosshair::GameSprite; g.flash=FlashMode::Original;
		}
		return g;
	}
	// The display list path is only needed once something deviates from the original picture.
	[[nodiscard]] constexpr bool NeedsSpritePath() const {
		return interpolation || aspect!=AspectMode::Arcade4x3 || filter!=SpriteFilter::Nearest || hdSprites || crosshair!=Crosshair::GameSprite;
	}
	void Sanitize() {
		renderScale=std::clamp(renderScale,0.5f,2.0f); fpsLimit=std::clamp(fpsLimit,0,1000); debandStrength=std::clamp(debandStrength,0.f,1.f);
		saturation=std::clamp(saturation,0.f,2.f); contrast=std::clamp(contrast,0.5f,2.f); gamma=std::clamp(gamma,0.5f,2.f); bloomStrength=std::clamp(bloomStrength,0.f,1.5f);
		hdrBoost=std::clamp(hdrBoost,0.f,1.f); paperWhite=std::clamp(paperWhite,80.f,500.f); peakNits=std::clamp(peakNits,paperWhite,4000.f);
		scanlines=std::clamp(scanlines,0.f,1.f); mask=std::clamp(mask,0.f,1.f); curvature=std::clamp(curvature,0.f,0.5f); mirrorGlass=std::clamp(mirrorGlass,0.f,1.f); crosshairSize=std::clamp(crosshairSize,0.3f,3.f);
	}
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(GraphicsConfig, interpolation,vsync,fpsLimit,aspect,edgeFill,edgeAim,hudEdges,integerScaling,bezel,filter,renderScale,hdSprites,
	deband,debandStrength,grading,saturation,contrast,gamma,bloom,bloomStrength,hdr,hdrBoost,paperWhite,peakNits,crt,scanlines,mask,curvature,mirrorGlass,crosshair,crosshairSize,flash)

struct PlayerCheats { bool energy=false, gunPower=false, rockets=false; };
struct CheatState {
	std::array<PlayerCheats,2> player{};
	bool credits99=false;             // credits live in battery-backed CMOS, not in work RAM
	bool protectVehicle=false;        // stage 3 truck and stage 6 SWAT van
	int  startStage=1;                // 1..7, used by the next game start
	[[nodiscard]] bool AnyActive() const { return credits99||protectVehicle||std::ranges::any_of(player,[](auto&p){return p.energy||p.gunPower||p.rockets;}); }
};

// Controller actions and their default buttons. Bit n = SDL gamepad button n; bits 26 and 27 are the left and right trigger.
enum PadAction { PadFire, PadBomb, PadStart, PadCoin, PadMenu, PadActions };
inline constexpr std::array<uint32_t,PadActions> DefaultBinds{ 1u<<27|1u<<0, 1u<<26|1u<<1|1u<<2, 1u<<6, 1u<<4, 1u<<3 };
// A joystick, arcade gun or Wii remote that points at the screen: where it points is where you shoot.
// x0/x1/y0/y1: what the axis reads at the left, right, top and bottom edge of the window. Buttons: see Guns.hpp, -1 = none.
struct GunBind {
	std::string id,path,name; int ax=-1,ay=-1; float x0=-1,x1=1,y0=-1,y1=1; int fire=-1,bomb=-1,start=-1,coin=-1;
	[[nodiscard]] bool Set() const { return !id.empty()&&ax>=0&&ay>=0&&x0!=x1&&y0!=y1; }
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(GunBind, id, path, name, ax, ay, x0, x1, y0, y1, fire, bomb, start, coin)
struct InputConfig {
	bool twoMice=false; float volume=0.8f; bool mute=false; bool fullscreen=false;
	int  padPlayer=0;                 // who the first controller plays: 0 = player 1 (together with the mouse), 1 = player 2
	int  padSpeed=5;                  // 1..10
	float deadZone=0.15f; bool rumble=true;
	std::array<uint32_t,PadActions> binds=DefaultBinds;
	std::array<GunBind,2> guns{};     // per player
	bool wii=false;                   // look for Wii remotes
	bool outputs=false;               // recoil signals over TCP, see Outputs.hpp
	// Gives an action one button. An action that loses its last button that way gets the old ones in return.
	void Bind(int action,uint32_t bit) {
		const uint32_t old=binds[size_t(action)];
		for(auto& b:binds) if(&b!=&binds[size_t(action)] && (b&bit)) { b&=~bit; if(!b) b=old&~bit; }
		binds[size_t(action)]=bit;
	}
	void Sanitize() {
		volume=std::clamp(volume,0.f,1.f); padPlayer=std::clamp(padPlayer,0,1); padSpeed=std::clamp(padSpeed,1,10); deadZone=std::clamp(deadZone,0.f,0.5f);
		for(auto& b:binds) if(!(b&=0x0fffffffu)) { binds=DefaultBinds; break; }
	}
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(InputConfig, twoMice, volume, mute, fullscreen, padPlayer, padSpeed, deadZone, rumble, binds, guns, wii, outputs)

struct GameConfig { bool freePlay=true; bool dutch=false; bool pauseInMenu=true; std::string graphicsCard; };   // graphicsCard: name, empty = automatic. Not with the picture settings, so a preset does not change it
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(GameConfig, freePlay, dutch, pauseInMenu, graphicsCard)

// The player's own music instead of the music of the arcade board. Effects and speech always stay.
enum class MusicSource { Arcade, Genesis, Soundtrack };
NLOHMANN_JSON_SERIALIZE_ENUM(MusicSource, {{MusicSource::Arcade,"arcade"},{MusicSource::Genesis,"genesis"},{MusicSource::Soundtrack,"soundtrack"}})
struct MusicSet { std::string folder; std::array<std::string,MusicSlots> files{}; };   // folder: empty = <data>/music/...; file: empty = pick by name, "-" = arcade music
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MusicSet, folder, files)
struct MusicConfig { MusicSource source=MusicSource::Arcade; float volume=0.7f; MusicSet genesis{},soundtrack{};
	[[nodiscard]] MusicSet& Current() { return source==MusicSource::Soundtrack?soundtrack:genesis; } };
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MusicConfig, source, volume, genesis, soundtrack)

struct Config {
	GraphicsConfig gfx{}; InputConfig input{}; GameConfig game{}; MusicConfig music{};
	// Cheats are deliberately not persisted: every session starts clean.
	static std::expected<Config,std::string> Load(const std::filesystem::path& p) {
		std::ifstream f(p); if(!f) return Config{};
		try { auto j=nlohmann::json::parse(f); Config c; c.gfx=j.value("graphics",GraphicsConfig{}); c.input=j.value("input",InputConfig{}); c.game=j.value("game",GameConfig{}); c.music=j.value("music",MusicConfig{}); c.music.volume=std::clamp(c.music.volume,0.f,1.f); c.gfx.Sanitize(); c.input.Sanitize(); return c; }
		catch(const std::exception& e) { return std::unexpected(std::string(e.what())); }
	}
	std::expected<void,std::string> Save(const std::filesystem::path& p) const {
		auto tmp=p; tmp+=".tmp";
		{ std::ofstream f(tmp); if(!f) return std::unexpected(tr("cannot write: ","kan niet schrijven: ")+p.string()); nlohmann::json j{{"graphics",gfx},{"input",input},{"game",game},{"music",music}}; for(auto& part:j) for(auto& v:part) if(v.is_number_float()) v=std::round(v.get<double>()*1e4)/1e4; f<<j.dump(2); }   // 0.8, not 0.800000011920929
		std::error_code ec; std::filesystem::rename(tmp,p,ec); if(ec) return std::unexpected(ec.message()); return {};
	}
};
} // namespace t2
