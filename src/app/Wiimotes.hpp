// Wiimotes - Wii remotes that are paired with the computer, or connected through a DolphinBar in mode 4. SDL knows their
// buttons but not their camera, and the camera is what makes them point: it sees the two lights of the sensor bar.
#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
namespace t2 {
// One picture of the camera -> where the remote points: 0..1, x to the right and y down.
struct WiiPointer {
	bool Feed(const uint8_t* ir12);           // 12 bytes of "extended" camera data; false = no light seen
	float x=0.5f,y=0.5f;
private:
	float hx_=0,hy_=0,x0_=511.5f,y0_=383.5f; bool pair_=false;   // half the distance between the lights, for when one is out of sight
};
class Wiimotes {
public:
	// Button n = bit n of the remote's own two button bytes, high byte first.
	enum Button { Two, One, B, A, Minus, Home=7, Left, Right, Down, Up, Plus };
	struct State { bool live=false, seen=false; float x=0.5f,y=0.5f; uint32_t buttons=0; };
	~Wiimotes(){ Enable(false); }
	void Enable(bool on);
	void Scan(double now);                     // from the main loop; only does something when a device came or went
	[[nodiscard]] std::vector<State> Get();    // live remotes, in the order they were found
	void Rumble(int i);                        // a short tick
private:
	struct Remote; void Run(std::stop_token st);
	std::vector<std::shared_ptr<Remote>> all_; std::mutex mx_; std::jthread th_; bool on_=false; uint32_t change_=0; double next_=0;
};
}
