// Midway Y-Unit main board, Terminator 2 configuration (LA4).
// Hardware behaviour follows MAME's midyunit driver (BSD-3-Clause,
// Alex Pasadyn, Zsolt Vasvari, Ernesto Corvi, Aaron Giles).
#pragma once
#include "tms34010.hpp"
#include "soundboard.hpp"
#include <array>
#include <vector>
#include <string>
#include <functional>
#include <map>

struct RomSet { std::vector<uint8_t> main; std::vector<uint8_t> gfx; std::vector<uint8_t> u3,u12,u13; };

// One blitter command, exactly as the game issued it.
// x,y are relative to the visible page; in tube (unmirrored) space.
struct Blit { uint32_t gfx; int16_t x,y; uint16_t w,h; int16_t rowbytes; uint16_t pal; uint8_t color,cmd; };

struct Frame {
	static constexpr int MaxW=512, MaxH=256;
	int width=0,height=0;
	std::vector<uint16_t> pix;             // pen indices, width*height (unmirrored, as the tube is driven)
	std::array<uint16_t,0x1000> pal{};     // xRGB1555
	std::vector<Blit> blits;               // display list of the visible page
	// Everything not reproducible from 'blits': pen index plus LayerBelow/LayerAbove.
	static constexpr uint16_t LayerBelow=0x4000, LayerAbove=0x8000;
	std::vector<uint16_t> layer;
	int row0=0,col0=0; uint64_t number=0;
};

struct Inputs { uint16_t in0=0xffff,in1=0xffff,dsw=0xffff&~0x2000&~0x0004; uint8_t gun_x[2]={0x80,0x80},gun_y[2]={0x80,0x80}; };

struct YUnit {
	Tms34010 cpu; SoundBoard snd; Inputs in; Frame frame;
	std::vector<uint16_t> ram,rom,vram,cmos,palram; std::vector<uint8_t> gfx;
	uint64_t now=0; uint64_t frames=0;     // ns since power-on
	bool recompiled=true; bool capture=true;
	std::function<void(YUnit&)> on_vblank; // runs once per simulation tick, before the game's own vblank IRQ
	std::function<void(uint16_t)> on_sound;
	std::function<bool(uint16_t)> sound_filter;   // true: the sound board does not get this command
	void sound_command(uint8_t c){ snd.write(cpu_now(),uint16_t(0xfd00|c)); }
	int wide_margin=0;                     // columns beyond 0..400 the host asked for; excluded from blitter timing
	bool flash[8]{}; bool recoil[2]{};

	explicit YUnit(const RomSet& r);
	void reset();
	void run_frame();                      // advance exactly one 54.706840 Hz video frame
	uint16_t read(uint32_t a); void write(uint32_t a,uint16_t v);
	// typed RAM access by TMS34010 bit address
	uint16_t peek16(uint32_t a)const{return ram[(a>>4)&0xffff];} void poke16(uint32_t a,uint16_t v){ram[(a>>4)&0xffff]=v;}
	uint32_t peek32(uint32_t a)const{return peek16(a)|uint32_t(peek16(a+16))<<16;} void poke32(uint32_t a,uint32_t v){poke16(a,uint16_t(v));poke16(a+16,uint16_t(v>>16));}
	static constexpr double RefreshHz=4000000.0/(253*289);
	uint64_t cpu_now()const{return now-(cpu.m_icount>0?uint64_t(cpu.m_icount)*160:0);}
private:
	std::array<uint16_t,0x1000> pens{}; uint16_t dma[16]{}; uint16_t prot_res=0,prot_seq[3]{}; int prot_idx=0; uint32_t cmos_page=0; bool vbank=false,autoerase=false; uint8_t adc=0;
	uint64_t next_line=0,dma_done=~0ull,slice_end=0; int vcount=0; bool frame_done=false; double line_frac=0;
	// Pixel provenance. blit: absolute blit number; CPU write: number of the latest blit | CpuBit; 0 = erased.
	static constexpr uint32_t CpuBit=0x80000000u;
	std::vector<uint32_t> own; std::vector<Blit> log; uint32_t log_base=1; uint32_t page_mark[2]={1,1};
	uint32_t next_id()const{return log_base+uint32_t(log.size());}
	void scanline(); void draw_line(int sl); void dma_go(uint16_t cmd); void dma_draw(uint16_t cmd,int x,int y,int w,int h,uint32_t off,int rb,uint16_t pal,uint8_t col); void run_slice(); void finish_frame();
	friend class Tms34010;
};
// Software reference compositor for the display list; returns pen indices like Frame::pix.
std::vector<uint16_t> compose(const Frame& f,const std::vector<uint8_t>& gfx);
// implemented by the generated recompiled program (or the stub when absent)
void recomp_run(Tms34010& c);
extern const bool recomp_available;
RomSet load_romset(const std::string& zip_or_dir,std::string& err);
