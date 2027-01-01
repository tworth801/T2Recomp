#include "Pads.hpp"
#include "lang.hpp"
#include <cmath>
namespace t2 {
Pads::~Pads(){ for(auto&p:pads_)if(p.h)SDL_CloseGamepad(p.h); }
void Pads::AddMappings(const std::filesystem::path& f){
	std::error_code ec; if(!std::filesystem::exists(f,ec))return;
	const auto u=f.u8string(); SDL_AddGamepadMappingsFromFile(std::string(u.begin(),u.end()).c_str());
}
void Pads::Update(double now,float dead){
	for(auto&p:pads_)if(p.h&&!SDL_GamepadConnected(p.h)){ news=tr("Controller disconnected: ","Controller losgekoppeld: ")+Name(&p); SDL_CloseGamepad(p.h); p={}; }
	auto skipped=[&](SDL_JoystickID id){return id&&(id==skip_[0]||id==skip_[1]);}; for(auto&p:pads_)if(p.h&&skipped(SDL_GetGamepadID(p.h))){ SDL_CloseGamepad(p.h); p={}; }
	// Ask SDL for the list instead of waiting for "added" events: those can be lost before the main loop runs.
	if(now>=nextScan_){ nextScan_=now+0.5; int n=0; SDL_JoystickID* ids=SDL_GetGamepads(&n);
		for(int i=0;ids&&i<n;i++){ if(skipped(ids[i]))continue;
			if(std::ranges::any_of(pads_,[&](auto&p){return p.h&&SDL_GetGamepadID(p.h)==ids[i];}))continue;
			auto at=std::ranges::find_if(pads_,[](auto&p){return !p.h;}); if(at==pads_.end())break;
			if((at->h=SDL_OpenGamepad(ids[i])))news=tr("Controller connected: ","Controller aangesloten: ")+Name(&*at); }
		SDL_free(ids); }
	for(auto&p:pads_)if(p.h){
		uint32_t b=0; for(int i=0;i<SDL_GAMEPAD_BUTTON_COUNT&&i<26;i++)if(SDL_GetGamepadButton(p.h,SDL_GamepadButton(i)))b|=1u<<i;
		auto ax=[&](SDL_GamepadAxis a){return std::clamp(SDL_GetGamepadAxis(p.h,a)/32767.f,-1.f,1.f);};
		if(ax(SDL_GAMEPAD_AXIS_LEFT_TRIGGER)>0.3f)b|=PadLT; if(ax(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>0.3f)b|=PadRT;
		p.pressed=b&~p.held; p.held=b; p.blocked&=b;
		// Either stick aims. Round dead zone, then rescaled so that slow movement stays possible right outside it.
		float x=ax(SDL_GAMEPAD_AXIS_LEFTX),y=ax(SDL_GAMEPAD_AXIS_LEFTY); const float rx=ax(SDL_GAMEPAD_AXIS_RIGHTX),ry=ax(SDL_GAMEPAD_AXIS_RIGHTY);
		if(std::hypot(rx,ry)>std::hypot(x,y)){x=rx;y=ry;}
		const float m=std::hypot(x,y),k=m>dead?std::min(1.f,(m-dead)/(1-dead))/m:0; p.x=x*k; p.y=y*k; }
	// Whoever plays first becomes number one, so an idle or phantom device cannot keep player 1 from a real controller.
	for(size_t i=0;i<pads_.size();i++){ auto&p=pads_[i]; if(!p.h||p.used||(!p.pressed&&std::hypot(p.x,p.y)<0.4f))continue; p.used=true;
		for(size_t j=0;j<i;j++)if(!pads_[j].used){std::swap(pads_[i],pads_[j]);break;} }
}
void Pads::BlockHeld(){ for(auto&p:pads_)p.blocked=p.held; }
uint32_t Pads::Pressed() const { uint32_t b=0; for(auto&p:pads_)b|=p.pressed; return b; }
uint32_t Pads::Held() const { uint32_t b=0; for(auto&p:pads_)b|=p.held; return b; }
float Pads::StickX() const { float v=0; for(auto&p:pads_)if(std::abs(p.x)>std::abs(v))v=p.x; return v; }
float Pads::StickY() const { float v=0; for(auto&p:pads_)if(std::abs(p.y)>std::abs(v))v=p.y; return v; }
void Pads::Rumble(const Pad* p) const { if(p&&p->h)SDL_RumbleGamepad(p->h,0x5000,0x9000,80); }
std::string Pads::Name(const Pad* p){ const char* n=p&&p->h?SDL_GetGamepadName(p->h):nullptr; return n?n:"controller"; }
std::string Pads::ButtonNames(uint32_t mask) const {
	const auto type=pads_[0].h?SDL_GetGamepadType(pads_[0].h):SDL_GAMEPAD_TYPE_XBOXONE;
	const bool ps=type==SDL_GAMEPAD_TYPE_PS3||type==SDL_GAMEPAD_TYPE_PS4||type==SDL_GAMEPAD_TYPE_PS5, nin=type==SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO||type==SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
	auto name=[&](int i)->std::string{
		if(1u<<i==PadLT)return ps?"L2":nin?"ZL":"LT"; if(1u<<i==PadRT)return ps?"R2":nin?"ZR":"RT";
		switch(SDL_GetGamepadButtonLabelForType(type,SDL_GamepadButton(i))){case SDL_GAMEPAD_BUTTON_LABEL_A:return "A";case SDL_GAMEPAD_BUTTON_LABEL_B:return "B";case SDL_GAMEPAD_BUTTON_LABEL_X:return "X";case SDL_GAMEPAD_BUTTON_LABEL_Y:return "Y";
			case SDL_GAMEPAD_BUTTON_LABEL_CROSS:return tr("Cross","Kruis");case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:return tr("Circle","Rondje");case SDL_GAMEPAD_BUTTON_LABEL_SQUARE:return tr("Square","Vierkant");case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:return tr("Triangle","Driehoek");default:break;}
		switch(i){case SDL_GAMEPAD_BUTTON_SOUTH:return "A";case SDL_GAMEPAD_BUTTON_EAST:return "B";case SDL_GAMEPAD_BUTTON_WEST:return "X";case SDL_GAMEPAD_BUTTON_NORTH:return "Y";
			case SDL_GAMEPAD_BUTTON_BACK:return ps?"Share":nin?"-":"View";case SDL_GAMEPAD_BUTTON_START:return ps?"Options":nin?"+":"Start";case SDL_GAMEPAD_BUTTON_GUIDE:return "Home";
			case SDL_GAMEPAD_BUTTON_LEFT_STICK:return "L3";case SDL_GAMEPAD_BUTTON_RIGHT_STICK:return "R3";case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:return ps?"L1":nin?"L":"LB";case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:return ps?"R1":nin?"R":"RB";
			case SDL_GAMEPAD_BUTTON_DPAD_UP:return tr("D-pad up","D-pad omhoog");case SDL_GAMEPAD_BUTTON_DPAD_DOWN:return tr("D-pad down","D-pad omlaag");case SDL_GAMEPAD_BUTTON_DPAD_LEFT:return tr("D-pad left","D-pad links");case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:return tr("D-pad right","D-pad rechts");
			default:return tr("Button ","Knop ")+std::to_string(i);} };
	std::string s; for(int i:{27,26})if(mask&1u<<i)s+=(s.empty()?"":", ")+name(i); for(int i=0;i<26;i++)if(mask&1u<<i)s+=(s.empty()?"":", ")+name(i); return s.empty()?"-":s;
}
}
