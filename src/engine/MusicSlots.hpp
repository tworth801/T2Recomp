// MusicSlots.hpp - the moments of the game that can have music of their own, and how the player's files are matched to them.
#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <string>
#include <vector>
namespace t2 {
enum MusicSlot { MusicTitle, MusicLevel1, MusicLevel7=MusicLevel1+6, MusicComplete, MusicContinue, MusicEnding, MusicSlots };

// The sound board takes one byte per command: 0x01..0x1f are its music, 0x00 stops everything, the rest are effects and speech.
namespace sndcmd { inline constexpr int StopAll=0x00, Attract=0x01, LastMusic=0x1f, LevelDone=0x0c; }

// Follows the game: which moment is it now? Fed once per frame and with every sound command.
struct MusicDirector {
	int slot=MusicTitle;
	void Frame(int stage,bool alive) {
		if(alive) {
			if(!playing_) { playing_=true; done_=false; }
			stage%=20; if(stage!=stage_) { stage_=stage; done_=false; }
			slot=stage>7?MusicEnding:done_?MusicComplete:stage>=1?MusicLevel1+stage-1:slot;
		} else if(playing_) { playing_=false; slot=MusicContinue; }
	}
	void Command(int c) {
		if(!playing_) { if(c==sndcmd::Attract) slot=MusicTitle; return; }
		if(c==sndcmd::LevelDone && slot<MusicComplete) { done_=true; slot=MusicComplete; }
	}
	void Reset() { *this={}; }
private:
	bool playing_=false,done_=false; int stage_=0;
};

// Gives every moment the best fitting file name, or -1. First names and numbers, then the files that are left, in order.
inline std::array<int,MusicSlots> MatchTracks(const std::vector<std::string>& names) {
	static const std::array<std::vector<const char*>,MusicSlots> words{{
		{"title","intro","opening","main theme","menu"}, {"battlefield","future","battle","war","2029"}, {"hideout","hide out","human","shelter"}, {"truck","connor","convoy"}, {"skynet"},
		{"cyberdyne","dyson"}, {"swat","helicopter","van chase"}, {"steel","t-1000","t1000","final boss"}, {"complete","clear","bonus","victory"}, {"continue","game over","gameover","high score"}, {"ending","credits","end title","it's over","goodbye"} }};
	std::array<int,MusicSlots> out; out.fill(-1); std::vector<std::string> low; std::vector<char> used(names.size());
	for(auto n:names) { if(const auto d=n.find_last_of('.');d!=std::string::npos)n.resize(d); for(char& c:n) c=c=='_'?' ':char(std::tolower(static_cast<unsigned char>(c))); low.push_back(n); }
	auto take=[&](int s,auto&& fits){ if(out[size_t(s)]<0) for(size_t i=0;i<low.size();i++) if(!used[i]&&fits(low[i])) { out[size_t(s)]=int(i); used[i]=1; return; } };
	for(int l=0;l<7;l++) take(MusicLevel1+l,[&](const std::string& n){ for(const char* w:{"level","stage","mission","lvl"}) for(auto p=n.find(w);p!=std::string::npos;p=n.find(w,p+1)) {
		p+=std::char_traits<char>::length(w); while(p<n.size()&&(n[p]==' '||n[p]=='-'||n[p]=='0'))p++; if(p<n.size()&&n[p]=='1'+l&&(p+1==n.size()||!std::isdigit(static_cast<unsigned char>(n[p+1]))))return true; if(p>=n.size())break; } return false; });
	for(int s=0;s<MusicSlots;s++) take(s,[&](const std::string& n){ return std::ranges::any_of(words[size_t(s)],[&](const char* w){return n.find(w)!=std::string::npos;}); });
	for(int l=0;l<7;l++) take(MusicLevel1+l,[](const std::string&){return true;});
	return out;
}
}
