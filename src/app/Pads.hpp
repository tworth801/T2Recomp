// Pads.hpp - every controller SDL3 knows (Xbox, PlayStation, Switch, 8BitDo...), plugged in at any moment.
#pragma once
#include "EngineConfig.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <filesystem>
#include <string>
namespace t2 {
// Buttons are bits: bit n = SDL_GamepadButton n, plus two for the triggers. Same positions on every brand.
inline constexpr uint32_t PadLT=1u<<26, PadRT=1u<<27;
[[nodiscard]] constexpr uint32_t PadBit(SDL_GamepadButton b){ return 1u<<unsigned(b); }

class Pads {
public:
	struct Pad { SDL_Gamepad* h=nullptr; bool used=false; uint32_t held=0,pressed=0,blocked=0; float x=0,y=0; };
	~Pads();
	void AddMappings(const std::filesystem::path& file);      // gamecontrollerdb.txt, optional
	void Rescan(){ nextScan_=0; }
	void Skip(std::array<SDL_JoystickID,2> ids){ skip_=ids; }  // used as an arcade gun, see Guns.hpp
	void Update(double now,float deadZone);                   // once per frame, after the event loop
	void BlockHeld();                                         // buttons that are down now do nothing until released
	// Player 0/1 -> controller, or null. The first controller that is really used is number one.
	[[nodiscard]] const Pad* ForPlayer(int player,int firstPlays) const { const auto& p=pads_[size_t(player^firstPlays)]; return p.h?&p:nullptr; }
	[[nodiscard]] static bool Down(const Pad* p,uint32_t mask){ return p&&(p->held&~p->blocked&mask); }
	[[nodiscard]] uint32_t Pressed() const;                   // newly pressed on any controller
	[[nodiscard]] uint32_t Held() const;
	[[nodiscard]] float StickX() const; [[nodiscard]] float StickY() const;   // strongest stick of all, for the menu
	void Rumble(const Pad* p) const;
	[[nodiscard]] static std::string Name(const Pad* p);
	[[nodiscard]] std::string ButtonNames(uint32_t mask) const;   // in the words of the first controller
	std::string news;                                         // connected / disconnected; the caller shows and clears it
private:
	std::array<Pad,8> pads_{}; std::array<SDL_JoystickID,2> skip_{}; double nextScan_=0;
};
}
