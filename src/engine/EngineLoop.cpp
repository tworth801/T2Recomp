#include "EngineLoop.hpp"
#include <cmath>
#include <fstream>
namespace t2 {
using namespace std::chrono;
EngineLoop::EngineLoop(std::unique_ptr<YUnit> hw,std::filesystem::path nv):hw_(std::move(hw)),nvram_(std::move(nv)){
	hw_->on_vblank=[this](YUnit& y){ ApplyCheats(y); FollowMusic(); };
	hw_->sound_filter=[this](uint16_t v){
		if((v&0x300)!=0x100) return false;                       // not a command
		const int c=v&0xff; if(c>sndcmd::LastMusic) return false;
		lastMusic_=c; music_.Command(c); musicSlot=music_.slot; return c!=sndcmd::StopAll&&(ownMusic_>>music_.slot&1)!=0; };
}
EngineLoop::~EngineLoop(){ Stop(); }
void EngineLoop::Start(){ { std::scoped_lock l(mx_); EnsureNvram(); hw_->reset(); hw_->snd.out.clear(); } th_=std::jthread([this](std::stop_token s){Run(s);}); }
void EngineLoop::Stop(){ if(th_.joinable()){th_.request_stop();th_.join();} std::scoped_lock l(mx_); if(ticks) SaveNvram(); }

// Runs inside the emulated vertical blank, before the game reads its variables for the next frame.
void EngineLoop::ApplyCheats(YUnit& hw){
	YUnitMemoryBridge ram=Bridge();
	ram.ApplyCheats(cheats); watch.ApplyFrozen(ram);
	hw.cpu.protect_vehicle=cheats.protectVehicle;
	hw.rom[(map::StartStageRom-0xFF800000u)>>4]=uint16_t(std::clamp(cheats.startStage,1,7));
	// A small extra margin when interpolating: sprites sliding in are then known before they show.
	const int margin=ExtraColumns(gfx_.aspect)+(gfx_.interpolation?40:0); culling_.Apply(ram,margin); hw.wide_margin=margin;
}
// Once per frame. When a moment with a file begins, the board's music stops; when one without begins, the board picks it up again.
void EngineLoop::FollowMusic(){
	YUnitMemoryBridge m=Bridge(); auto rd=[&](map::BitAddr a){return int(m.Read<uint16_t>(a).value_or(0));};
	music_.Frame(rd(map::Stage),rd(map::Player[0]+map::player::Energy)||rd(map::Player[1]+map::player::Energy)); musicSlot=music_.slot;
	const bool quiet=ownMusic_>>music_.slot&1; if(quiet==boardQuiet_) return; boardQuiet_=quiet;
	if(quiet) hw_->sound_command(sndcmd::StopAll); else if(lastMusic_) hw_->sound_command(uint8_t(lastMusic_));
}
// "Exit to game over" leaves the test menu with the switch still closed; the board then asks to open it. That screen never moves
// and has exactly this many lit dots.
void EngineLoop::WatchTestMenu(bool on){
	int lit=0; if(on){ const auto& f=hw_->frame; for(int y=0;y<f.height;y++) for(int x=0;x<f.width;x++) lit+=(f.pal[f.pix[size_t(y*Frame::MaxW+x)]&0xfff]&0x7fff)!=0; }
	exitFrames_=lit==2988?exitFrames_+1:0; if(exitFrames_>=15) testMenuDone=true;
}
void EngineLoop::ApplyInput(const PadInput& p){
	uint16_t a=0xffff,b=0xffff; auto on=[](uint16_t& r,uint16_t m,bool v){if(v)r&=uint16_t(~m);};
	on(a,0x0010,p.gun[0].trigger);on(a,0x0020,p.gun[0].bomb);on(a,0x1000,p.gun[1].trigger);on(a,0x2000,p.gun[1].bomb);
	
	// The program rejects a coin switch that stays closed (jammed coin), so a key press becomes one short pulse.
	for(size_t i=0;i<2;i++){ if(p.coin[i]&&!coinHeld_[i])coinPulse_[i]=6; coinHeld_[i]=p.coin[i]; on(b,uint16_t(1u<<i),coinPulse_[i]>0); if(coinPulse_[i]>0)--coinPulse_[i]; }
	on(b,0x0004,p.start[0]);on(b,0x0020,p.start[1]);on(b,0x0010,p.test);on(b,0x0040,p.service);
	hw_->in.in0=a;hw_->in.in1=b;
	// Free play takes two settings together: price source = DIP switches (0x40 on) and coinage 000 (0x38 off).
	hw_->in.dsw=freePlay_?uint16_t((Inputs{}.dsw|0x0040)&~0x0038):Inputs{}.dsw;
	// The ADC keeps its clamped value (menus and name entry read it); the player routine gets the exact column.
	const int edge=AimColumns(gfx_); hw_->cpu.wide_aim=edge>0;
	for(int i=0;i<2;i++) hw_->cpu.aim_x[i]=int16_t(std::clamp<long>(std::lround(p.gun[size_t(i)].x*float(map::PlayfieldW-1)),-edge,map::PlayfieldW-1+edge));
	for(int i=0;i<2;i++){ hw_->in.gun_x[i]=uint8_t(255-std::lround(std::clamp(p.gun[i].x,0.f,1.f)*255)); hw_->in.gun_y[i]=uint8_t(std::lround(std::clamp(p.gun[i].y,0.f,1.f)*255)); }
}
void EngineLoop::StepOnce(bool silent){
	const auto t0=Clock::now(); hw_->run_frame(); simMs=duration<double,std::milli>(Clock::now()-t0).count(); ++ticks; for(int i=0;i<2;i++)recoil[i]=hw_->recoil[i];
	std::vector<float> a; a.swap(hw_->snd.out); if(silent) return;
	auto f=std::make_shared<Frame>(hw_->frame); std::scoped_lock l(io_); out_.push_back(std::move(f)); while(out_.size()>4)out_.pop_front();
	if(audio_.size()<60000) audio_.insert(audio_.end(),a.begin(),a.end());
}
void EngineLoop::Run(std::stop_token st){
	auto origin=Clock::now(); int64_t n=0;
	while(!st.stop_requested()){
		const auto due=origin+duration_cast<Clock::duration>(Tick(n+1));
		if(due-Clock::now()>milliseconds(2)) std::this_thread::sleep_until(due-milliseconds(2));
		while(Clock::now()<due) std::this_thread::yield();
		if(Clock::now()-due>milliseconds(120)){origin=Clock::now();n=0;} else ++n;     // after a stall: resync, never fast-forward
		if(paused_) continue;
		PadInput in; { std::scoped_lock l(io_); in=in_; }
		{ std::scoped_lock l(mx_); ApplyInput(in); StepOnce(); WatchTestMenu(in.test); }
		lastTickNs_=due.time_since_epoch().count();
	}
}
EngineLoop::Snapshot EngineLoop::Poll(){
	Snapshot s; { std::scoped_lock l(io_); s.fresh.assign(out_.begin(),out_.end()); out_.clear(); }
	const auto since=Clock::now().time_since_epoch()-Clock::duration(lastTickNs_.load());
	s.alpha=float(std::clamp(duration<double>(since).count()*TickHz,0.0,1.0)); s.simStalled=paused_; return s;
}
std::vector<float> EngineLoop::TakeAudio(){ std::scoped_lock l(io_); std::vector<float> a; a.swap(audio_); return a; }
void EngineLoop::SetInput(const PadInput& p){ std::scoped_lock l(io_); in_=p; }
void EngineLoop::SetGraphics(const GraphicsConfig& g){ std::scoped_lock l(mx_); gfx_=g; }

void EngineLoop::RunFrames(int n,const PadInput& p){ std::scoped_lock l(mx_); if(!ticks){EnsureNvram();hw_->reset();} for(int i=0;i<n;i++){ApplyInput(p);StepOnce();WatchTestMenu(p.test);} }
void EngineLoop::ResetGame(){ std::scoped_lock l(mx_); SaveNvram(); hw_->reset(); hw_->snd.out.clear(); music_.Reset(); lastMusic_=0; }
void EngineLoop::BootInto(int stage){
	const int keep=cheats.startStage; cheats.startStage=stage; hw_->reset(); PadInput p;
	auto hold=[&](int frames){ for(int i=0;i<frames;i++){ApplyInput(p);StepOnce(true);} };
	hold(400); p.coin[0]=true; hold(6); p.coin[0]=false; hold(6); p.coin[0]=true; hold(6); p.coin[0]=false; hold(40); p.start[0]=true; hold(6); p.start[0]=false; hold(20); cheats.startStage=keep;
}
void EngineLoop::JumpToStage(int s){ std::scoped_lock l(mx_); BootInto(s); }

// A blank battery RAM makes the board stop for "factory settings" and gun calibration. Do both once.
void EngineLoop::EnsureNvram(){
	{ std::ifstream f(nvram_,std::ios::binary); std::vector<uint16_t> c(hw_->cmos.size()); if(f&&f.read(reinterpret_cast<char*>(c.data()),std::streamsize(c.size()*2))){hw_->cmos=c;return;} }
	std::ranges::fill(hw_->cmos,uint16_t(0)); hw_->reset(); PadInput p; auto hold=[&](int n){for(int i=0;i<n;i++){ApplyInput(p);StepOnce(true);}};
	auto shoot=[&](int gun,float x,float y){p.gun[gun].x=x;p.gun[gun].y=y;hold(60);p.gun[gun].trigger=true;hold(10);p.gun[gun].trigger=false;hold(50);};
	hold(100);p.gun[0].trigger=true;hold(10);p.gun[0].trigger=false;hold(190);
	for(int g=0;g<2;g++){shoot(g,0,0);shoot(g,0.498f,0.502f);shoot(g,1,1);} hold(80); SaveNvram();
}
void EngineLoop::SaveNvram(){ std::ofstream f(nvram_,std::ios::binary); f.write(reinterpret_cast<const char*>(hw_->cmos.data()),std::streamsize(hw_->cmos.size()*2)); }
}
