// Log.hpp - SDL's log also goes to <data>/logs/T2Recomp.log. The logs of the last few runs are kept (T2Recomp-1.log is the newest of them).
#pragma once
#include <SDL3/SDL.h>
#include <filesystem>
#include <fstream>
namespace t2 {
inline void OpenLog(const std::filesystem::path& data) {
	static std::ofstream out; std::error_code ec; const auto dir=data/"logs"; std::filesystem::create_directories(dir,ec);
	auto name=[&](int i){return dir/(i?"T2Recomp-"+std::to_string(i)+".log":std::string("T2Recomp.log"));};
	for(int i=3;i>0;i--) std::filesystem::rename(name(i-1),name(i),ec);
	out.open(name(0)); if(!out) return;
	SDL_SetLogOutputFunction([](void*,int,SDL_LogPriority,const char* m){ out<<SDL_GetTicks()<<" ms  "<<m<<std::endl; },nullptr);
}
}
