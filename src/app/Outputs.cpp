#include "Outputs.hpp"
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
using Len=int;
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>
using SOCKET=int; using Len=socklen_t; static constexpr int INVALID_SOCKET=-1;
#define closesocket close
#endif
#include <SDL3/SDL.h>
#include <array>
#include <vector>
namespace t2 {
static void NonBlocking(SOCKET s){
#ifdef _WIN32
	u_long on=1; ioctlsocket(s,FIONBIO,&on);
#else
	fcntl(s,F_SETFL,O_NONBLOCK);
#endif
	int one=1; setsockopt(s,IPPROTO_TCP,TCP_NODELAY,reinterpret_cast<const char*>(&one),sizeof one);
}
void Outputs::Enable(bool on){
	if(on==th_.joinable())return;
	if(on)th_=std::jthread([this](std::stop_token s){Run(s);}); else { th_.request_stop(); th_.join(); st_=Off; }
}
void Outputs::Run(std::stop_token stop){
#ifdef _WIN32
	WSADATA w; if(WSAStartup(MAKEWORD(2,2),&w)){st_=PortBusy;return;}
#endif
	SOCKET srv=INVALID_SOCKET; std::vector<SOCKET> cl; double retry=0;
	constexpr int N=6; static constexpr const char* names[N]={"P1_CtmRecoil","P2_CtmRecoil","P1_Damaged","P2_Damaged","P1_Life","P2_Life"}; std::array<int,N> sent{}; std::array<double,2> since{},hurt{}; std::array<int,2> life0{};
	auto send1=[](SOCKET s,const std::string& m){ return ::send(s,m.c_str(),Len(m.size()),
#ifdef _WIN32
		0
#else
		MSG_NOSIGNAL
#endif
		)==int(m.size()); };
	auto all=[&](const std::string& m){ std::erase_if(cl,[&](SOCKET s){ if(send1(s,m))return false; closesocket(s); return true; }); };
	while(!stop.stop_requested()){
		const double now=double(SDL_GetTicksNS())*1e-9;
		if(srv==INVALID_SOCKET&&now>=retry){ retry=now+3; srv=::socket(AF_INET,SOCK_STREAM,0); sockaddr_in a{}; a.sin_family=AF_INET; a.sin_port=htons(Port); a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);   // this computer only
#ifdef _WIN32
			int one=1; setsockopt(srv,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,reinterpret_cast<const char*>(&one),sizeof one);
#else
			int one=1; setsockopt(srv,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);
#endif
			if(::bind(srv,reinterpret_cast<sockaddr*>(&a),sizeof a)||::listen(srv,4)){ closesocket(srv); srv=INVALID_SOCKET; st_=PortBusy; } else NonBlocking(srv); }
		if(srv!=INVALID_SOCKET){ for(SOCKET s;(s=::accept(srv,nullptr,nullptr))!=INVALID_SOCKET;){ NonBlocking(s); std::string m="mame_start = term2\r"; for(int i=0;i<N;i++)m+=std::string(names[i])+" = "+std::to_string(sent[size_t(i)])+"\r"; if(send1(s,m))cl.push_back(s); else closesocket(s); }
			std::erase_if(cl,[](SOCKET s){ char b[256]; const auto n=::recv(s,b,sizeof b,0); if(n!=0)return false; closesocket(s); return true; }); st_=cl.empty()?Waiting:Connected; }
		std::array<int,N> v{}; const auto* r=recoil.load(); const bool q=quiet;
		for(size_t p=0;p<2;p++){ const bool on=r&&!q&&r[p]; if(!on)since[p]=0; else if(since[p]==0)since[p]=now;
			v[p]=on&&now-since[p]<0.15;                                                   // never leave a solenoid switched on, whatever the game does
			const int l=life[p]; if(l<life0[p]&&l>=0)hurt[p]=now+0.1; life0[p]=l; v[2+p]=!q&&now<hurt[p]; v[4+p]=l; }
		for(size_t i=0;i<size_t(N);i++)if(v[i]!=sent[i]){ sent[i]=v[i]; all(std::string(names[i])+" = "+std::to_string(v[i])+"\r"); }
		SDL_Delay(2); }
	std::string bye; for(int i=0;i<4;i++)bye+=std::string(names[i])+" = 0\r"; all(bye+"mame_stop = 1\r"); for(SOCKET s:cl)closesocket(s); if(srv!=INVALID_SOCKET)closesocket(srv);
#ifdef _WIN32
	WSACleanup();
#endif
}
}
