#include "Music.hpp"
#include "lang.hpp"
#define DR_MP3_IMPLEMENTATION
#include "dr_libs/dr_mp3.h"
#define DR_FLAC_IMPLEMENTATION
#define DR_FLAC_NO_OGG
#include "dr_libs/dr_flac.h"
#define DR_WAV_IMPLEMENTATION
#include "dr_libs/dr_wav.h"
#include <algorithm>
#include <cmath>
namespace fs=std::filesystem;
namespace t2 {
fs::path FromUtf8(const std::string& s){ return fs::path(std::u8string(s.begin(),s.end())); }
std::string ToUtf8(const fs::path& p){ const auto u=p.u8string(); return {u.begin(),u.end()}; }
static std::string Ext(const fs::path& p){ auto e=ToUtf8(p.extension()); for(char& c:e)c=char(std::tolower(static_cast<unsigned char>(c))); return e; }

struct Music::Source {
	drmp3 mp3{}; drflac* flac=nullptr; drwav wav{}; int kind=0,ch=0,rate=0; std::vector<float> buf;
	bool Open(const fs::path& p){ const auto e=Ext(p);
#ifdef _WIN32
		if(e==".mp3"&&drmp3_init_file_w(&mp3,p.c_str(),nullptr))kind=1; else if(e==".flac"&&(flac=drflac_open_file_w(p.c_str(),nullptr)))kind=2; else if(e==".wav"&&drwav_init_file_w(&wav,p.c_str(),nullptr))kind=3;
#else
		if(e==".mp3"&&drmp3_init_file(&mp3,p.c_str(),nullptr))kind=1; else if(e==".flac"&&(flac=drflac_open_file(p.c_str(),nullptr)))kind=2; else if(e==".wav"&&drwav_init_file(&wav,p.c_str(),nullptr))kind=3;
#endif
		if(kind==1){ch=int(mp3.channels);rate=int(mp3.sampleRate);} if(kind==2){ch=flac->channels;rate=int(flac->sampleRate);} if(kind==3){ch=wav.channels;rate=int(wav.sampleRate);}
		if(!kind||ch<1||ch>8||rate<4000||!Read(256))return false; Rewind(); return true; }
	size_t Read(size_t frames){ buf.resize(frames*size_t(ch)); return kind==1?size_t(drmp3_read_pcm_frames_f32(&mp3,frames,buf.data())):kind==2?size_t(drflac_read_pcm_frames_f32(flac,frames,buf.data())):size_t(drwav_read_pcm_frames_f32(&wav,frames,buf.data())); }
	void Rewind(){ if(kind==1)drmp3_seek_to_pcm_frame(&mp3,0); if(kind==2)drflac_seek_to_pcm_frame(flac,0); if(kind==3)drwav_seek_to_pcm_frame(&wav,0); }
	~Source(){ if(kind==1)drmp3_uninit(&mp3); if(kind==2)drflac_close(flac); if(kind==3)drwav_uninit(&wav); }
};
Music::Music(fs::path data):data_(std::move(data)){}
Music::~Music(){ Close(); }
void Music::Close(){ if(st_)SDL_DestroyAudioStream(st_); st_=nullptr; src_.reset(); }
fs::path Music::FolderPath(const MusicConfig& c) const { const bool t=c.source==MusicSource::Soundtrack; const auto& s=t?c.soundtrack:c.genesis; return s.folder.empty()?data_/"music"/(t?"soundtrack":"genesis"):FromUtf8(s.folder); }
uint32_t Music::Slots() const { uint32_t b=0; for(size_t i=0;i<file_.size();i++)if(!file_[i].empty()&&!bad_.contains(file_[i]))b|=1u<<i; return b; }

void Music::Refresh(const MusicConfig& c){
	file_={}; list_.clear(); bad_.clear(); if(c.source==MusicSource::Arcade)return;
	const auto& set=c.source==MusicSource::Soundtrack?c.soundtrack:c.genesis; const fs::path dir=FolderPath(c); std::error_code ec; if(set.folder.empty())fs::create_directories(dir,ec);
	for(fs::directory_iterator i(dir,ec),end;!ec&&i!=end;i.increment(ec)){const auto e=Ext(i->path());if(e==".mp3"||e==".flac"||e==".wav")list_.push_back(i->path());}
	// "2 x" before "10 x": numbers in a name count as numbers
	auto key=[](const fs::path& p){ std::string o,n; for(char ch:ToUtf8(p.filename())+" "){ if(ch>='0'&&ch<='9'){n+=ch;continue;} if(!n.empty()){if(n.size()<9)o+=std::string(9-n.size(),'0');o+=n;n.clear();} o+=char(std::tolower(static_cast<unsigned char>(ch))); } return o; };
	std::ranges::sort(list_,{},key); std::vector<std::string> names; std::vector<fs::path> left;
	for(auto& p:list_)if(std::ranges::none_of(set.files,[&](auto& f){return !f.empty()&&FromUtf8(f)==p;})){left.push_back(p);names.push_back(ToUtf8(p.filename()));}
	const auto m=MatchTracks(names); for(size_t i=0;i<file_.size();i++){ const auto& f=set.files[i]; if(f=="-")continue; if(!f.empty()){if(const auto p=FromUtf8(f);fs::exists(p,ec))file_[i]=p;} else if(m[i]>=0)file_[i]=left[size_t(m[i])]; }
}
void SDLCALL Music::Fill(void* self,SDL_AudioStream* st,int more,int){
	auto& m=*static_cast<Music*>(self); int empty=0; while(more>0&&m.src_&&empty<2){ const size_t n=m.src_->Read(2048); if(!n){m.src_->Rewind();empty++;continue;} empty=0; const int b=int(n*size_t(m.src_->ch)*4); SDL_PutAudioStreamData(st,m.src_->buf.data(),b); more-=b; }
}
void Music::Open(const fs::path& p){
	auto s=std::make_unique<Source>(); if(!p.empty()&&!s->Open(p)){ bad_.insert(p); problem=tr("This music file cannot be played: ","Dit muziekbestand kan niet worden afgespeeld: ")+ToUtf8(p.filename()); SDL_Log("%s",problem.c_str()); s.reset(); } if(p.empty())s.reset();
	if(s&&!st_){ const SDL_AudioSpec a{SDL_AUDIO_F32,2,48000}; st_=SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&a,Fill,this); running_=false; if(!st_)return; }
	if(st_){ SDL_LockAudioStream(st_); SDL_ClearAudioStream(st_); src_=std::move(s); if(src_){const SDL_AudioSpec a{SDL_AUDIO_F32,src_->ch,src_->rate};SDL_SetAudioStreamFormat(st_,&a,nullptr);} SDL_UnlockAudioStream(st_); }
}
void Music::Update(int slot,bool paused,float gain,float dt){
	const auto& f=file_[size_t(std::clamp(slot,0,MusicSlots-1))]; const fs::path want=bad_.contains(f)?fs::path():f;
	if(want!=now_&&!paused){ fade_-=dt*3; if(fade_<=0||now_.empty()){ now_=want; Open(want); fade_=1; } } else if(want==now_)fade_=std::min(1.f,fade_+dt*3);
	if(!st_)return; SDL_SetAudioStreamGain(st_,gain*std::max(0.f,fade_)); const bool run=src_&&!paused; if(run!=running_){running_=run;if(run)SDL_ResumeAudioStreamDevice(st_);else SDL_PauseAudioStreamDevice(st_);}
}
}
