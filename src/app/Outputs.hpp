// Outputs - tells other programs on this computer what the guns do, in the words of MAME's network output: a TCP server on
// port 8000, lines "name = value" that end in \r. MAMEHooker and Hook of the Reaper can drive a recoil solenoid with it.
#pragma once
#include <atomic>
#include <string>
#include <thread>
namespace t2 {
class Outputs {
public:
	static constexpr int Port=8000;
	enum Status { Off, Waiting, Connected, PortBusy };
	~Outputs(){ Enable(false); }
	void Enable(bool on);
	[[nodiscard]] Status State() const { return st_; }
	// The game's own signals, set whenever they change. 'quiet' (paused, in the menu) lets go of everything.
	std::atomic<const std::atomic<bool>*> recoil{nullptr}; std::atomic<bool> quiet{false}; std::atomic<int> life[2]{};
private:
	void Run(std::stop_token s); std::jthread th_; std::atomic<Status> st_{Off};
};
}
