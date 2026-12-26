// Williams ADPCM sound board (A-14733): MC6809E + YM2151 + OKI MSM6295 + AD7524 DAC.
// Behaviour follows MAME's williamssound.cpp (BSD-3-Clause, Aaron Giles).
#pragma once
#include "m6809.hpp"
#include "ymfm_opm.h"
#include <vector>
#include <span>
#include <cstdint>
class Biquad { public: double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
	void lowpass(double fc,double q,double fs,double g);
	double run(double x){double y=b0*x+z1; z1=b1*x-a1*y+z2; z2=b2*x-a2*y; return y;} };
class SoundBoard final : public M6809::Bus, public ymfm::ymfm_interface {
public:
	static constexpr double SampleRate = 3579545.0/64.0;    // 55930.39 Hz, native YM2151 rate
	SoundBoard();
	void set_roms(std::span<const uint8_t> u3,std::span<const uint8_t> u12,std::span<const uint8_t> u13);
	void reset();
	void run_until(uint64_t ns);
	void write(uint64_t ns,uint16_t data);
	void reset_line(uint64_t ns,bool asserted);
	bool irq_state(uint64_t ns){run_until(ns);return m_int;}
	std::vector<float> out;                                 // interleaved stereo, drained by the host
	uint8_t rd(uint16_t a) override; void wr(uint16_t a,uint8_t v) override;
	void ymfm_set_timer(uint32_t n,int32_t clocks) override { m_tmr[n]= clocks<0?~0ull:m_now+uint64_t(clocks*1e9/3579545.0); }
	void ymfm_update_irq(bool on) override { cpu.firq=on; }
	std::vector<uint8_t> cmdlog; 
private:
	M6809 cpu; ymfm::ym2151 ym;
	std::vector<uint8_t> m_u3,m_u12,m_u13; uint8_t m_ram[0x2000]{},m_hidden[16]{};
	uint8_t m_bank=0,m_okibank=0,m_latch=0,m_dac=0x80; bool m_int=false,m_halt=false;
	uint64_t m_now=0,m_tmr[2]={~0ull,~0ull},m_irqclr=~0ull; double m_nextsample=0,m_okiphase=0;
	struct Voice{bool on=false;uint32_t pos=0,end=0;bool lo=false;int sig=0,step=0;int vol=0;} m_v[4]; int m_okicmd=-1; double m_okiout=0;
	uint8_t oki_rom(uint32_t a); void oki_w(uint8_t v); uint8_t oki_r(); void oki_clock(); void sample();
	Biquad fl,fr,fd,fo1,fo2; double m_dcx=0,m_dcy=0;
};
