// EngineLoop - fixed 54.706840 Hz simulation thread, decoupled from presentation.
#pragma once
#include "EngineConfig.hpp"
#include "RamWatch.hpp"
#include "SceneBuilder.hpp"
#include "YUnitMemoryBridge.hpp"
#include "yunit.hpp"
#include <atomic>
#include <chrono>
#include <deque>
#include <filesystem>
#include <mutex>
#include <thread>
namespace t2 {
using Clock=std::chrono::steady_clock;
// 4 MHz pixel clock / (253 x 289): the exact period as a rational number, so no drift accumulates.
using Tick=std::chrono::duration<int64_t,std::ratio<253*289,4000000>>;
inline constexpr double TickHz=4000000.0/(253.0*289.0);
static_assert(TickHz>54.7068&&TickHz<54.7069);

struct GunInput { float x=0.5f,y=0.5f; bool trigger=false,bomb=false; };            // 0..1 across the 4:3 playfield; x goes beyond with edgeAim
struct PadInput { std::array<GunInput,2> gun; std::array<bool,2> start{},coin{}; bool service=false,test=false; };

class EngineLoop {
public:
	EngineLoop(std::unique_ptr<YUnit> hw,std::filesystem::path nvram);
	~EngineLoop();
	void Start(); void Stop();
	void SetInput(const PadInput& p);
	void SetGraphics(const GraphicsConfig& g);
	void SetFreePlay(bool on){ freePlay_=on; }   // the cabinet's own DIP switches; no coins needed
	void SetPaused(bool p){ paused_=p; }  bool Paused() const { return paused_; }
	void ResetGame();                         // power cycle
	void JumpToStage(int stage);              // power cycle, insert coin, start on that stage

	void RunFrames(int n,const PadInput& p);  // synchronous stepping without the thread (tests, tools)

	struct Snapshot { std::vector<FramePtr> fresh; float alpha=1; bool simStalled=false; };
	Snapshot Poll();                          // render thread: new frames since last call + interpolation phase
	std::vector<float> TakeAudio();
	// Exclusive access for menus (cheats, scanner). Keep it short: it holds up the simulation.
	template<class F> void WithMachine(F&& f){ std::scoped_lock l(mx_); YUnitMemoryBridge b=Bridge(); f(*hw_,b); }
	CheatState cheats; RamWatch watch;        // guarded by WithMachine
	std::atomic<double> simMs{0}; std::atomic<uint64_t> ticks{0}; std::atomic<bool> recoil[2]{};
private:
	void Run(std::stop_token st); void StepOnce(bool silent=false); void ApplyCheats(YUnit& hw); void ApplyInput(const PadInput&); void EnsureNvram(); void SaveNvram(); void BootInto(int stage);
	YUnitMemoryBridge Bridge(){ return {std::span(reinterpret_cast<uint8_t*>(hw_->ram.data()),hw_->ram.size()*2),std::span(hw_->cmos)}; }
	std::unique_ptr<YUnit> hw_; std::filesystem::path nvram_; std::mutex mx_,io_; std::jthread th_;
	std::deque<FramePtr> out_; std::vector<float> audio_; PadInput in_; GraphicsConfig gfx_; CullingHook culling_; std::atomic<bool> paused_{false},freePlay_{false}; std::atomic<int64_t> lastTickNs_{0}; std::array<int,2> coinPulse_{}; std::array<bool,2> coinHeld_{};
};
}
