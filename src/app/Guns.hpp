// Guns - everything that points at a place on the screen instead of pushing the crosshair along: arcade guns and analog
// joysticks that Windows shows as a game controller (DirectInput), and Wii remotes.
#pragma once
#include "EngineConfig.hpp"
#include "Wiimotes.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <string>
#include <vector>
namespace t2 {
class Guns {
public:
	// Buttons: n = button n, 1000+hat*4+direction = a hat.
	struct Out { bool on=false,moved=false,fire=false,bomb=false,start=false,coin=false; float x=0.5f,y=0.5f; std::string name; };   // x,y: 0..1 across the window
	~Guns(){ Close(); }
	void Close(){ for(auto& d:dev_)if(d.j)SDL_CloseJoystick(d.j); dev_.clear(); wii_.Enable(false); }   // before SDL_Quit
	void Update(double now,const InputConfig& c);
	[[nodiscard]] const Out& For(int player) const { return out_[size_t(player)]; }
	[[nodiscard]] std::array<SDL_JoystickID,2> Taken() const { return taken_; }   // these are not ordinary controllers any more
	[[nodiscard]] uint32_t WiiPressed() const { return wiiHit_; }                  // newly pressed on any Wii remote, for the menus
	[[nodiscard]] uint32_t WiiHeld() const { return wiiHeld_; }
	[[nodiscard]] int WiiCount() const { return wiiCount_; }
	void Kick(int player);                       // recoil: rumble, when the device has it
	void Block();                                // buttons that are down now do nothing until released

	// Setting one up: shoot at three corners, then press the button for every other action.
	enum Step { TopLeft, TopRight, BottomRight, AskBomb, AskStart, AskCoin };
	static constexpr float Lo=0.1f, Hi=0.9f;     // where the targets are, as a part of the window
	void StartSetup(int player){ Block(); player_=player; step_=TopLeft; problem_=0; key_.clear(); made_={}; }
	void CancelSetup(){ player_=-1; }
	void SkipStep(InputConfig& c){ if(player_>=0&&step_>=AskBomb)Next(c); }
	[[nodiscard]] int SetupPlayer() const { return player_; } [[nodiscard]] int SetupStep() const { return step_; } [[nodiscard]] int SetupProblem() const { return problem_; }   // 1: no movement seen
	bool Setup(InputConfig& c);                  // once per frame; true when a player's gun was saved
private:
	struct Dev { SDL_Joystick* j=nullptr; SDL_JoystickID id=0; int wii=-1; std::string guid,path,name; std::vector<float> ax; std::vector<int> down,hit,blocked; bool seen=true; };
	bool Next(InputConfig& c); static bool Has(const std::vector<int>& v,int b){ return std::ranges::find(v,b)!=v.end(); }
	std::vector<Dev> dev_; Wiimotes wii_; std::array<Out,2> out_; std::array<SDL_JoystickID,2> taken_{}; std::array<int,2> which_{-1,-1}; std::array<std::array<float,2>,2> last_{{{-9,-9},{-9,-9}}}; double next_=0; uint32_t wiiHeld_=0,wiiHit_=0; int wiiCount_=0;
	int player_=-1,step_=0,problem_=0; std::string key_; GunBind made_; std::array<std::vector<float>,3> shot_;
};
}
