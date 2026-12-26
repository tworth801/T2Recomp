import re
S='@DEV@/ref/mame/src/devices/cpu/tms34010/'; D='@T2@/src/core/'
rd=lambda f:open(S+f).read()
fix=lambda t:re.sub(r'tms34(?:0x0|010)_device|tms340x0_device','Tms34010',t)
LIC='''// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
// Derived from the MAME TMS34010 core (Alex Pasadyn, Zsolt Vasvari, Aaron Giles).
// Modified: detached from the MAME framework, 34020 support removed.
'''
h=rd('tms34010.h')
cls=h[h.index('class tms340x0_device'):h.index('class tms34010_device')]
enum_reg=re.search(r'enum\s*\{\s*REG_HESYNC.*?\};',h,re.S).group(0)
ints='\n'.join(re.findall(r'#define TMS34010_(?:INT1|INT2|HI|DI|WV).*',h))
a=cls.index('typedef void (tms340x0_device::*pixel_write_func)')
b=cls.index('address_space_config m_program_config')
types=cls[a:b]
c=cls.index('uint16_t plane_mask() const;')
decl=cls[c:cls.rindex('};')]
decl=re.sub(r'\bvirtual ([^;]*?)( = 0)?;',r'// \1',decl)
hdr=LIC+'''#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
using offs_t = uint32_t; using u16 = uint16_t; using u8 = uint8_t; using u32 = uint32_t;
struct YUnit;
'''+enum_reg+'\n'+ints+'''
class Tms34010 {
public:
	struct XY { int16_t x; int16_t y; };
	YUnit*          m_bus = nullptr;
	uint16_t*       m_ram = nullptr;      // 0x01000000-0x010fffff
	const uint16_t* m_rom = nullptr;      // 0xff800000-0xffffffff
	uint32_t m_pc=0, m_ppc=0, m_st=0;
'''+types+'''
	pixel_write_func m_pixel_write=nullptr; pixel_read_func m_pixel_read=nullptr;
	raster_op_func m_raster_op=nullptr; pixel_op_func m_pixel_op=nullptr;
	uint32_t m_pixel_op_timing=0, m_convsp=0, m_convdp=0, m_convmp=0;
	int32_t m_gfxcycles=0; uint8_t m_pixelshift=0, m_executing=0;
	static constexpr bool m_is_34020=false;
	int m_icount=0;
	union Reg { int32_t reg; XY xy; } m_regs[31]{};
	uint16_t m_IOregs[64]{};
	uint16_t m_shiftreg[8*512]{};

	uint16_t bus_r(uint32_t a);            // slow path, implemented by YUnit
	void     bus_w(uint32_t a, uint16_t v);
	void     m_to_shiftreg_cb(uint32_t a, uint16_t* sr);
	void     m_from_shiftreg_cb(uint32_t a, uint16_t* sr);
	uint16_t fetch(uint32_t a) const { return a >= 0xff800000u ? m_rom[(a-0xff800000u)>>4] : const_cast<Tms34010*>(this)->rw(a); }
	uint16_t rw(uint32_t a) {
		if ((a & 0xfff00000u) == 0x01000000u) return m_ram[(a>>4)&0xffff];
		if (a >= 0xff800000u) return m_rom[(a-0xff800000u)>>4];
		return bus_r(a);
	}
	uint32_t TMS34010_RDMEM_WORD(offs_t A) { return rw(A); }
	uint32_t TMS34010_RDMEM_DWORD(offs_t A) { uint32_t r=rw(A); return r|(uint32_t(rw(A+16))<<16); }
	void TMS34010_WRMEM_WORD(offs_t A, uint32_t V) {
		if ((A & 0xfff00000u) == 0x01000000u) { m_ram[(A>>4)&0xffff]=uint16_t(V); return; }
		bus_w(A, uint16_t(V));
	}
	void TMS34010_WRMEM_DWORD(offs_t A, uint32_t V) { TMS34010_WRMEM_WORD(A,V); TMS34010_WRMEM_WORD(A+16,V>>16); }
	uint16_t ROPCODE() { uint32_t p=m_pc; m_pc+=16; return fetch(p); }
	int16_t PARAM_WORD() { uint32_t p=m_pc; m_pc+=16; return int16_t(fetch(p)); }
	int32_t PARAM_LONG() { uint32_t p=m_pc; m_pc+=32; return int32_t(fetch(p)|(uint32_t(fetch(p+16))<<16)); }
	int16_t PARAM_WORD_NO_INC() { return int16_t(fetch(m_pc)); }
	int32_t PARAM_LONG_NO_INC() { return int32_t(fetch(m_pc)|(uint32_t(fetch(m_pc+16))<<16)); }
	uint32_t pc() const { return m_ppc; }
	void execute_op(uint16_t op) { (this->*s_opcode_table[op>>4])(op); }
	void reset();
	void set_irq0(bool on) { if(on) m_IOregs[REG_INTPEND]|=TMS34010_INT1; else m_IOregs[REG_INTPEND]&=~TMS34010_INT1; }
	void io_register_w(uint32_t offset, uint16_t data);
	uint16_t io_register_r(uint32_t offset);
	void run_interpreter();                // until m_icount <= 0
	// ---- game-code hooks (addresses are LA4). Checked by interpreter and generated code alike.
	bool protect_vehicle=false;            // stage 6: the police helicopter may no longer ram the van
	bool wide_aim=false;                   // take the aim column from the host instead of the 8-bit gun ADC
	int16_t aim_x[2]={200,200};            // playfield column per player; may lie outside 0..399 in widescreen
	static constexpr uint32_t HookVanRammed=0xffcad990u, HookAimScaled=0xffc56b80u;
	static constexpr bool is_hook(uint32_t pc) { return pc==HookVanRammed || pc==HookAimScaled; }
	bool code_hook() {                     // called with m_pc on a hook address; true = m_pc was redirected
		if (m_pc==HookVanRammed && protect_vehicle) { m_pc=0xffcad790u; m_icount-=2; return true; }
		// A9 = player structure, A3 = aim point just scaled from the gun ADC to playfield pixels (y:x)
		if (m_pc==HookAimScaled && wide_aim) {
			const uint32_t pl=uint32_t(m_regs[9].reg);
			if (pl==0x010a2300u || pl==0x010a28b0u) m_regs[3].xy.x=aim_x[pl==0x010a28b0u];
		}
		return false;
	}
	typedef void (Tms34010::*opcode_func)(uint16_t op);
	static const opcode_func s_opcode_table[65536 >> 4];
'''+decl+'};\n'
hdr=hdr.replace('REG_HESYNC = 0','REG_HESYNC = 0')
open(D+'tms34010.hpp','w').write(fix(hdr))
def cut020(t):
    return t
ops=rd('34010ops.hxx'); i=ops.index('    34020 INSTRUCTIONS'); i=ops.rindex('/****',0,i); ops=ops[:i]
gfx=rd('34010gfx.hxx'); gfx=re.sub(r'(if \(!P_FLAG\(\)\) )?LOGGFX\(\(.*?\)\);\n','\n',gfx)
gfx=gfx.replace('machine().debug_break();','')
gfx=re.sub(r'if \(!m_(to|from)_shiftreg_cb.isnull\(\)\)',r'if (true)',gfx)
gfx=re.sub(r'osd_printf_debug\(.*?\);',';',gfx).replace('34010gfx.hxx','tms34010_gfx.inl')
tbl=rd('34010tbl.hxx'); j=tbl.index('tms34020_device::opcode_func') if 'tms34020_device::opcode_func' in tbl else len(tbl)
tbl=tbl[:tbl.rindex('};',0,j)+3] if j<len(tbl) else tbl
fld=rd('34010fld.hxx')
FIX='''// T2 (LA4) freeze after the film clips: 0xffce64f0 hands a 16-bit palette slot to the waiting
// process with a 32-bit move, dragging along the uninitialised word next to it. The palette
// fader at 0xffda43c0 then indexes far outside its table and never ends. Keep only the slot.
#define T2_FILM_SLOT_FIX(v)  (m_ppc == 0xffce64f0u ? ((v) & 0xffffu) : (v))
void tms340x0_device::move1_no_no_a (uint16_t op) { int32_t o1 = PARAM_WORD(); int32_t o2 = PARAM_WORD(); uint32_t data = RFIELD1(AREG(SRCREG(op))+o1); data = T2_FILM_SLOT_FIX(data); WFIELD1(AREG(DSTREG(op))+o2,data); COUNT_CYCLES(5); }'''
n0=ops.count('move1_no_no_a'); ops=ops.replace('void tms340x0_device::move1_no_no_a (uint16_t op) { MOVE_NO_NO(1,A); }',FIX); assert 'T2_FILM' in ops
for n,t in(('ops',ops),('gfx',gfx),('tbl',tbl),('fld',fld)): open(D+f'tms34010_{n}.inl','w').write(LIC+fix(t))
m=rd('34010ops.h'); m=m[m.index('/* IO registers accessor'):m.rindex('#endif')]
m=m.replace('TMS34010_WRMEM_WORD(offset, (masked_data >> shift) | old);                  \\','TMS34010_WRMEM_WORD(offset + 0x20, (masked_data >> shift) | old);           \\')
assert 'WRMEM_WORD(offset + 0x20' in m
cpp=rd('tms34010.cpp')
sec=lambda a,b:cpp[cpp.index(a):cpp.index(b)]
p1=sec('/* status register definitions */','/* shortcuts for reading opcodes */')
p1=re.sub(r'\binline ','',p1)
p2=sec('/* read memory byte */','#include "34010fld.hxx"'); p2=re.sub(r'\binline ','',p2)
p2=re.sub(r'if \(!m_(to|from)_shiftreg_cb.isnull\(\)\)\n(.*?)\n\telse\n.*?\n',r'\2\n',p2)
p3=sec('/* Generate pending interrupts. */','''/***************************************************************************
    Reset the CPU emulation''')
p3=re.sub(r'\t\t/\* call the callback for externals \*/.*?m_pc\);\n','',p3,flags=re.S)
p4=sec('const tms340x0_device::pixel_write_func tms340x0_device::s_pixel_write_ops','''/***************************************************************************
    VIDEO TIMING HELPERS''')
out=LIC+'''#include "tms34010.hpp"
#include <bit>
#define logerror(...) ((void)0)
#define LOG(...) ((void)0)
namespace util { static inline int32_t sext(uint32_t v,unsigned w){return int32_t(v<<(32-w))>>(32-w);} }
static inline int64_t mul_32x32(int32_t a,int32_t b){return int64_t(a)*b;}
static inline uint64_t mulu_32x32(uint32_t a,uint32_t b){return uint64_t(a)*b;}
static inline uint8_t count_leading_zeros_32(uint32_t v){return uint8_t(std::countl_zero(v));}
static inline uint8_t count_leading_ones_32(uint32_t v){return uint8_t(std::countl_one(v));}
'''+m+p1+p2+'''
#include "tms34010_fld.inl"
#include "tms34010_tbl.inl"
#include "tms34010_ops.inl"
#include "tms34010_gfx.inl"
'''+p3+p4+'''
void Tms34010::reset()
{
	m_ppc=m_st=0; m_raster_op=nullptr; m_pixel_op=nullptr; m_convsp=m_convdp=m_convmp=0;
	m_gfxcycles=0; m_pixelshift=0; m_executing=0; m_icount=0;
	memset(m_regs,0,sizeof m_regs); memset(m_IOregs,0,sizeof m_IOregs); memset(m_shiftreg,0,sizeof m_shiftreg);
	set_pixel_function();
	m_pc = RLONG(0xffffffe0) & 0xfffffff0; RESET_ST();
}
void Tms34010::run_interpreter()
{
	m_executing=1; check_interrupt();
	do { if (is_hook(m_pc) && code_hook()) continue; m_ppc=m_pc; uint16_t op=ROPCODE(); execute_op(op); } while (m_icount>0);
	m_executing=0;
}
void Tms34010::io_register_w(uint32_t offset, uint16_t data)
{
	uint16_t oldreg=IOREG(offset); IOREG(offset)=data;
	switch (offset) {
	case REG_CONTROL: set_raster_op(); set_pixel_function(); break;
	case REG_PSIZE: set_pixel_function();
		switch(data){default: m_pixelshift=0;break;case 2:m_pixelshift=1;break;case 4:m_pixelshift=2;break;case 8:m_pixelshift=3;break;case 16:m_pixelshift=4;break;}
		break;
	case REG_DPYCTL: set_pixel_function(); break;
	case REG_CONVSP: m_convsp=1u<<(~data&0x1f); break;
	case REG_CONVDP: m_convdp=1u<<(~data&0x1f); break;
	case REG_INTENB: check_interrupt(); break;
	case REG_INTPEND:
		IOREG(REG_INTPEND)=oldreg;
		if(!(data&TMS34010_WV)) IOREG(REG_INTPEND)&=~TMS34010_WV;
		if(!(data&TMS34010_DI)) IOREG(REG_INTPEND)&=~TMS34010_DI;
		break;
	}
}
'''
open(D+'tms34010.cpp','w').write(fix(out))

# ---- inlinable operand-constant versions for generated code
o=open(D+'tms34010_ops.inl').read()
o=o[o.index('/***************************************************************************\n    MISC MACROS'):]
o=re.sub(r'#if 0.*?#endif','',o,flags=re.S)
o=re.sub(r'void Tms34010::(\w+)\s*\(uint16_t op\)',r'RC_INLINE void r_\1(const uint16_t op, const uint64_t P)',o)
o=o.replace('static const uint8_t fw_inc','static constexpr uint8_t fw_inc')
o=re.sub(r'\n\{(\n)',r'\n{ [[maybe_unused]] int k=0;\1',o) 
o=re.sub(r'(P\)) \{ (.*?) \}',r'\1 { [[maybe_unused]] int k=0; \2 }',o)
o=re.sub(r'\{ \[\[maybe_unused\]\] int k=0;( +\\)',r'{\1',o)
g='\n'.join(f'	void r_{n}(uint16_t op,uint64_t){{ Tms34010::{n}(op); }}' for n in 'pixblt_l_l pixblt_l_xy pixblt_xy_l pixblt_xy_xy pixblt_b_l pixblt_b_xy fill_l fill_xy line'.split())
m2=m; 
p1b=p1[:p1.index('/* Break up Status')]
open(D+'recomp_ops.hpp','w').write(LIC+'''// Same instruction semantics as tms34010_ops.inl, but operand words arrive as compile-time constants.
#pragma once
#include "tms34010.hpp"
#include <bit>
#if defined(_MSC_VER) && !defined(__clang__)
#define RC_INLINE __forceinline
#else
#define RC_INLINE inline __attribute__((always_inline))
#endif
#define logerror(...) ((void)0)
static inline int64_t mul_32x32(int32_t a,int32_t b){return int64_t(a)*b;}
static inline uint64_t mulu_32x32(uint32_t a,uint32_t b){return uint64_t(a)*b;}
static inline uint8_t count_leading_zeros_32(uint32_t v){return uint8_t(std::countl_zero(v));}
'''+fix(m2+p1b)+'''
struct RC : Tms34010 {
#define PARAM_WORD() (m_pc+=16, int16_t(P>>(16*(k++))))
#define PARAM_LONG() (m_pc+=32, k+=2, int32_t(uint32_t(P>>(16*(k-2)))))
#define PARAM_WORD_NO_INC() (int16_t(P))
#define PARAM_LONG_NO_INC() (int32_t(uint32_t(P)))
'''+o+g+'''
};
using RecompFn = void(*)(RC&);
struct RecompEntry { uint32_t pc; RecompFn fn; };
#define YIELD(next) if (r.m_icount <= 0) { r.m_pc = (next); return; }
#define I(pc_,next,name,op,imm) r.m_pc = (pc_)+16; r.r_##name(op,imm); YIELD(next)
#define S(pc_,next,name,op,imm) r.m_ppc = (pc_); r.m_pc = (pc_)+16; r.r_##name(op,imm); if (r.m_pc != (next) || r.m_icount <= 0) return;
#define J(pc_,name,op,imm) r.m_ppc = (pc_); r.m_pc = (pc_)+16; r.r_##name(op,imm); if (r.m_icount <= 0) return;
#define HOOK(pc_) r.m_pc = (pc_); if (r.code_hook()) return;
#define cN (r.m_st>>31&1)
#define cC (r.m_st>>30&1)
#define cZ (r.m_st>>29&1)
#define cV (r.m_st>>28&1)
''')
