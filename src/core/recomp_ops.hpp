// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
// Derived from the MAME TMS34010 core (Alex Pasadyn, Zsolt Vasvari, Aaron Giles).
// Modified: detached from the MAME framework, 34020 support removed.
// Same instruction semantics as tms34010_ops.inl, but operand words arrive as compile-time constants.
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
/* IO registers accessor */
#define IOREG(reg)                (m_IOregs[reg])
#define SMART_IOREG(reg)          (m_IOregs[m_is_34020 ? (int)REG020_##reg : (int)REG_##reg])
#define PBH()                     (IOREG(REG_CONTROL) & 0x0100)
#define PBV()                     (IOREG(REG_CONTROL) & 0x0200)



/***************************************************************************
    FIELD WRITE MACROS
***************************************************************************/

#define WFIELDMAC(MASK,MAX)                                                         \
	uint32_t shift = offset & 0x0f;                                                 \
	uint32_t masked_data = data & (MASK);                                           \
	uint32_t old;                                                                   \
																					\
	offset = offset & 0xfffffff0;                                                   \
																					\
	if (shift >= MAX)                                                               \
	{                                                                               \
		old = (uint32_t)TMS34010_RDMEM_DWORD(offset) & ~((MASK) << shift);          \
		TMS34010_WRMEM_DWORD(offset, (masked_data << shift) | old);                 \
	}                                                                               \
	else                                                                            \
	{                                                                               \
		old = (uint32_t)TMS34010_RDMEM_WORD(offset) & ~((MASK) << shift);           \
		TMS34010_WRMEM_WORD(offset, ((masked_data & (MASK)) << shift) | old);       \
	}

#define WFIELDMAC_BIG(MASK,MAX)                                                     \
	uint32_t shift = offset & 0x0f;                                                 \
	uint32_t masked_data = data & (MASK);                                           \
	uint32_t old;                                                                   \
																					\
	offset = offset & 0xfffffff0;                                                   \
																					\
	old = (uint32_t)TMS34010_RDMEM_DWORD(offset) & ~(uint32_t)((MASK) << shift);    \
	TMS34010_WRMEM_DWORD(offset, (uint32_t)(masked_data << shift) | old);           \
	if (shift >= MAX)                                                               \
	{                                                                               \
		shift = 32 - shift;                                                         \
		old = (uint32_t)TMS34010_RDMEM_WORD(offset + 0x20) & ~((MASK) >> shift);    \
		TMS34010_WRMEM_WORD(offset + 0x20, (masked_data >> shift) | old);           \
	}

#define WFIELDMAC_8()                                                               \
	if (true)                                                                       \
	{                                                                               \
		WFIELDMAC(0xff,9);                                                          \
	}

#define RFIELDMAC_8()                                                               \
	if (true)                                                                       \
	{                                                                               \
		RFIELDMAC(0xff,9);                                                          \
	}

#define WFIELDMAC_32()                                                              \
	if (offset & 0x0f)                                                              \
	{                                                                               \
		uint32_t shift = offset&0x0f;                                               \
		uint32_t old;                                                               \
		uint32_t hiword;                                                            \
		offset &= 0xfffffff0;                                                       \
		old =    ((uint32_t) TMS34010_RDMEM_DWORD (offset     )&(0xffffffff>>(0x20-shift)));   \
		hiword = ((uint32_t) TMS34010_RDMEM_DWORD (offset+0x20)&(0xffffffff<<shift));      \
		TMS34010_WRMEM_DWORD(offset     ,(data<<      shift) |old);                 \
		TMS34010_WRMEM_DWORD(offset+0x20,(data>>(0x20-shift))|hiword);              \
	}                                                                               \
	else                                                                            \
		TMS34010_WRMEM_DWORD(offset,data);


/***************************************************************************
    FIELD READ MACROS
***************************************************************************/

#define RFIELDMAC(MASK,MAX)                                                         \
	uint32_t shift = offset & 0x0f;                                                 \
	offset = offset & 0xfffffff0;                                                   \
																					\
	if (shift >= MAX)                                                               \
		ret = (TMS34010_RDMEM_DWORD(offset) >> shift) & (MASK);                     \
	else                                                                            \
		ret = (TMS34010_RDMEM_WORD(offset) >> shift) & (MASK);

#define RFIELDMAC_BIG(MASK,MAX)                                                     \
	uint32_t shift = offset & 0x0f;                                                 \
	offset = offset & 0xfffffff0;                                                   \
																					\
	ret = (uint32_t)TMS34010_RDMEM_DWORD(offset) >> shift;                          \
	if (shift >= MAX)                                                               \
		ret |= (TMS34010_RDMEM_WORD(offset + 0x20) << (32 - shift));                \
	ret &= MASK;

#define RFIELDMAC_32()                                                              \
	if (offset&0x0f)                                                                \
	{                                                                               \
		uint32_t shift = offset&0x0f;                                               \
		offset &= 0xfffffff0;                                                       \
		return (((uint32_t)TMS34010_RDMEM_DWORD (offset     )>>      shift) |       \
						  (TMS34010_RDMEM_DWORD (offset+0x20)<<(0x20-shift)));      \
	}                                                                               \
	else                                                                            \
		return TMS34010_RDMEM_DWORD(offset);


/* status register definitions */
#define STBIT_N         (1 << 31)
#define STBIT_C         (1 << 30)
#define STBIT_Z         (1 << 29)
#define STBIT_V         (1 << 28)
#define STBIT_P         (1 << 25)
#define STBIT_IE        (1 << 21)
#define STBIT_FE1       (1 << 11)
#define STBITS_F1       (0x1f << 6)
#define STBIT_FE0       (1 << 5)
#define STBITS_F0       (0x1f << 0)

/* register definitions and shortcuts */
#define N_FLAG()       (m_st & STBIT_N)
#define Z_FLAG()       (m_st & STBIT_Z)
#define C_FLAG()       (m_st & STBIT_C)
#define V_FLAG()       (m_st & STBIT_V)
#define P_FLAG()       (m_st & STBIT_P)
#define IE_FLAG()      (m_st & STBIT_IE)
#define FE0_FLAG()     (m_st & STBIT_FE0)
#define FE1_FLAG()     (m_st & STBIT_FE1)

/* register file access */
#define AREG(i)       (m_regs[i].reg)
#define AREG_XY(i)    (m_regs[i].xy)
#define AREG_X(i)     (m_regs[i].xy.x)
#define AREG_Y(i)     (m_regs[i].xy.y)
#define BREG(i)       (m_regs[30 - (i)].reg)
#define BREG_XY(i)    (m_regs[30 - (i)].xy)
#define BREG_X(i)     (m_regs[30 - (i)].xy.x)
#define BREG_Y(i)     (m_regs[30 - (i)].xy.y)
#define SP()          AREG(15)
#define FW(i)         ((m_st >> (i ? 6 : 0)) & 0x1f)
#define FWEX(i)       ((m_st >> (i ? 6 : 0)) & 0x3f)

/* opcode decode helpers */
#define SRCREG(O)       (((O) >> 5) & 0x0f)
#define DSTREG(O)       ((O) & 0x0f)
#define SKIP_WORD()     (m_pc += (2 << 3))
#define SKIP_LONG()     (m_pc += (4 << 3))
#define PARAM_K(O)      (((O) >> 5) & 0x1f)
#define PARAM_N(O)      ((O) & 0x1f)
#define PARAM_REL8(O)   ((int8_t)(O))

/* memory I/O */
#define WFIELD0(a,b)  (this->*s_wfield_functions[FW(0)])(a,b)
#define WFIELD1(a,b)  (this->*s_wfield_functions[FW(1)])(a,b)
#define RFIELD0(a)    (this->*s_rfield_functions[FWEX(0)])(a)
#define RFIELD1(a)    (this->*s_rfield_functions[FWEX(1)])(a)
#define WPIXEL(a,b)   (this->*m_pixel_write)(a,b)
#define RPIXEL(a)     (this->*m_pixel_read)(a)

/* Implied Operands */
#define SADDR()        BREG(0)
#define SADDR_X()      BREG_X(0)
#define SADDR_Y()      BREG_Y(0)
#define SADDR_XY()     BREG_XY(0)
#define SPTCH()        BREG(1)
#define DADDR()        BREG(2)
#define DADDR_X()      BREG_X(2)
#define DADDR_Y()      BREG_Y(2)
#define DADDR_XY()     BREG_XY(2)
#define DPTCH()        BREG(3)
#define OFFSET()       BREG(4)
#define WSTART_X()     BREG_X(5)
#define WSTART_Y()     BREG_Y(5)
#define WSTART_XY()    BREG_XY(5)
#define WEND_X()       BREG_X(6)
#define WEND_Y()       BREG_Y(6)
#define WEND_XY()      BREG_XY(6)
#define DYDX_X()       BREG_X(7)
#define DYDX_Y()       BREG_Y(7)
#define DYDX_XY()      BREG_XY(7)
#define COLOR0()       BREG(8)
#define COLOR1()       BREG(9)
#define COUNT()        BREG(10)
#define INC1_X()       BREG_X(11)
#define INC1_Y()       BREG_Y(11)
#define INC2_X()       BREG_X(12)
#define INC2_Y()       BREG_Y(12)
#define PATTRN()       BREG(13)
#define TEMP()         BREG(14)

/* I/O registers */
#define WINDOW_CHECKING()  ((IOREG(REG_CONTROL) >> 6) & 0x03)



/***************************************************************************
    INLINE SHORTCUTS
***************************************************************************/


struct RC : Tms34010 {
#define PARAM_WORD() (m_pc+=16, int16_t(P>>(16*(k++))))
#define PARAM_LONG() (m_pc+=32, k+=2, int32_t(uint32_t(P>>(16*(k-2)))))
#define PARAM_WORD_NO_INC() (int16_t(P))
#define PARAM_LONG_NO_INC() (int32_t(uint32_t(P)))
/***************************************************************************
    MISC MACROS
***************************************************************************/

#define ZEXTEND(val,width) if (width) (val) &= ((uint32_t)0xffffffff >> (32 - (width)))
#define SEXTEND(val,width) if (width) (val) = (int32_t)((val) << (32 - (width))) >> (32 - (width))

#define SXYTOL(val)   ((((int16_t)(val).y * m_convsp) + ((int16_t)(val).x << m_pixelshift)) + OFFSET())
#define DXYTOL(val)   ((((int16_t)(val).y * m_convdp) + ((int16_t)(val).x << m_pixelshift)) + OFFSET())
#define MXYTOL(val)   ((((int16_t)(val).y * m_convmp) + ((int16_t)(val).x << m_pixelshift)) + OFFSET())

#define COUNT_CYCLES(x)   m_icount -= x
#define COUNT_UNKNOWN_CYCLES(x) COUNT_CYCLES(x)

#define CORRECT_ODD_PC(x) do { if (m_pc & 0x0f) logerror("%s to PC=%08X\n", x, m_pc); m_pc &= ~0x0f; } while (0)



/***************************************************************************
    FLAG HANDLING MACROS
***************************************************************************/

#define SIGN(val)           ((val) & 0x80000000)

#define CLR_Z()                m_st &= ~STBIT_Z
#define CLR_V()                m_st &= ~STBIT_V
#define CLR_C()                m_st &= ~STBIT_C
#define CLR_N()                m_st &= ~STBIT_N
#define CLR_NZ()               m_st &= ~(STBIT_N | STBIT_Z)
#define CLR_CZ()               m_st &= ~(STBIT_C | STBIT_Z)
#define CLR_ZV()               m_st &= ~(STBIT_Z | STBIT_V)
#define CLR_NZV()              m_st &= ~(STBIT_N | STBIT_Z | STBIT_V)
#define CLR_NCZ()              m_st &= ~(STBIT_N | STBIT_C | STBIT_Z)
#define CLR_NCZV()             m_st &= ~(STBIT_N | STBIT_C | STBIT_Z | STBIT_V)

#define SET_V_BIT_LO(val,bit) m_st |= ((val) << (28 - (bit))) & STBIT_V
#define SET_V_BIT_HI(val,bit) m_st |= ((val) >> ((bit) - 28)) & STBIT_V
#define SET_V_LOG(val)        m_st |= (val) << 28
#define SET_Z_BIT_LO(val,bit) m_st |= ((val) << (29 - (bit))) & STBIT_Z
#define SET_Z_BIT_HI(val,bit) m_st |= ((val) >> ((bit) - 29)) & STBIT_Z
#define SET_Z_LOG(val)        m_st |= (val) << 29
#define SET_C_BIT_LO(val,bit) m_st |= ((val) << (30 - (bit))) & STBIT_C
#define SET_C_BIT_HI(val,bit) m_st |= ((val) >> ((bit) - 30)) & STBIT_C
#define SET_C_LOG(val)        m_st |= (val) << 30
#define SET_N_BIT(val,bit)    m_st |= ((val) << (31 - (bit))) & STBIT_N
#define SET_N_LOG(val)        m_st |= (val) << 31

#define SET_Z_VAL(val)        SET_Z_LOG((val) == 0)
#define SET_N_VAL(val)        SET_N_BIT(val, 31)
#define SET_NZ_VAL(val)       SET_Z_VAL(val); SET_N_VAL(val)
#define SET_V_SUB(a,b,r)      SET_V_BIT_HI(((a) ^ (b)) & ((a) ^ (r)), 31)
#define SET_V_ADD(a,b,r)      SET_V_BIT_HI(~((a) ^ (b)) & ((a) ^ (r)), 31)
#define SET_C_SUB(a,b)        SET_C_LOG((uint32_t)(b) > (uint32_t)(a))
#define SET_C_ADD(a,b)        SET_C_LOG((uint32_t)~(a) < (uint32_t)(b))
#define SET_NZV_SUB(a,b,r)    SET_NZ_VAL(r); SET_V_SUB(a,b,r)
#define SET_NZCV_SUB(a,b,r)   SET_NZV_SUB(a,b,r); SET_C_SUB(a,b)
#define SET_NZCV_ADD(a,b,r)   SET_NZ_VAL(r); SET_V_ADD(a,b,r); SET_C_ADD(a,b)

static constexpr uint8_t fw_inc[32] = { 32,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31 };


/***************************************************************************
    UNIMPLEMENTED INSTRUCTION
***************************************************************************/

RC_INLINE void r_unimpl(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	// Not all illegal opcodes cause TRAP 30 exceptions on TMS34010, and some games only work because of this:

	// 9 Ball Shootout calls to FFDF7468, expecting it
	// to execute the next instruction from FFDF7470
	// but the instruction at FFDF7460 is an 0x0001

	// Super High Impact executes 0x0007 at various entry points

	logerror("TMS34010 reserved opcode %04Xh encountered at %08x\n", op, m_ppc);
	COUNT_CYCLES(1);
}

RC_INLINE void r_illop(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	PUSH(m_pc);
	PUSH(m_st);
	RESET_ST();
	m_pc = RLONG(0xfffffc20);
	COUNT_UNKNOWN_CYCLES(16);

	/* extra check to prevent bad things */

}


/***************************************************************************
    X/Y OPERATIONS
***************************************************************************/

#define ADD_XY(R)                               \
{                                               \
	XY  a =  R##REG_XY(SRCREG(op));                 \
	XY *b = &R##REG_XY(DSTREG(op));                 \
	CLR_NCZV();                                  \
	b->x += a.x;                                \
	b->y += a.y;                                \
	SET_N_LOG(b->x == 0);                      \
	SET_C_BIT_LO(b->y, 15);                        \
	SET_Z_LOG(b->y == 0);                      \
	SET_V_BIT_LO(b->x, 15);                        \
	COUNT_CYCLES(1);                            \
}
RC_INLINE void r_add_xy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADD_XY(A); }
RC_INLINE void r_add_xy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADD_XY(B); }

#define SUB_XY(R)                               \
{                                               \
	XY  a =  R##REG_XY(SRCREG(op));                 \
	XY *b = &R##REG_XY(DSTREG(op));                 \
	CLR_NCZV();                                  \
	SET_N_LOG(a.x == b->x);                        \
	SET_C_LOG(a.y > b->y);                     \
	SET_Z_LOG(a.y == b->y);                        \
	SET_V_LOG(a.x > b->x);                     \
	b->x -= a.x;                                \
	b->y -= a.y;                                \
	COUNT_CYCLES(1);                            \
}
RC_INLINE void r_sub_xy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUB_XY(A); }
RC_INLINE void r_sub_xy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUB_XY(B); }

#define CMP_XY(R)                               \
{                                               \
	int16_t res;                                  \
	XY a = R##REG_XY(DSTREG(op));                   \
	XY b = R##REG_XY(SRCREG(op));                   \
	CLR_NCZV();                                  \
	res = a.x-b.x;                              \
	SET_N_LOG(res == 0);                       \
	SET_V_BIT_LO(res, 15);                     \
	res = a.y-b.y;                              \
	SET_Z_LOG(res == 0);                       \
	SET_C_BIT_LO(res, 15);                     \
	COUNT_CYCLES(1);                            \
}
RC_INLINE void r_cmp_xy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMP_XY(A); }
RC_INLINE void r_cmp_xy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMP_XY(B); }

#define CPW(R)                                  \
{                                               \
	int32_t res = 0;                              \
	int16_t x = R##REG_X(SRCREG(op));                 \
	int16_t y = R##REG_Y(SRCREG(op));                 \
												\
	CLR_V();                                     \
	res |= ((WSTART_X() > x) ? 0x20  : 0);       \
	res |= ((x > WEND_X())   ? 0x40  : 0);       \
	res |= ((WSTART_Y() > y) ? 0x80  : 0);       \
	res |= ((y > WEND_Y())   ? 0x100 : 0);       \
	R##REG(DSTREG(op)) = res;                       \
	SET_V_LOG(res != 0);                       \
	COUNT_CYCLES(1);                            \
}
RC_INLINE void r_cpw_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CPW(A); }
RC_INLINE void r_cpw_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CPW(B); }

// TODO: Handle cycles properly, currently we assume power of two
#define CVXYL(R)                                    \
{                                                   \
	R##REG(DSTREG(op)) = DXYTOL(R##REG_XY(SRCREG(op)));     \
	COUNT_CYCLES(3);                                \
}
RC_INLINE void r_cvxyl_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CVXYL(A); }
RC_INLINE void r_cvxyl_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CVXYL(B); }

#define MOVX(R)                                     \
{                                                   \
	R##REG(DSTREG(op)) = (R##REG(DSTREG(op)) & 0xffff0000) | (uint16_t)R##REG(SRCREG(op));    \
	COUNT_CYCLES(1);                                                                    \
}
RC_INLINE void r_movx_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVX(A); }
RC_INLINE void r_movx_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVX(B); }

#define MOVY(R)                                     \
{                                                   \
	R##REG(DSTREG(op)) = (R##REG(SRCREG(op)) & 0xffff0000) | (uint16_t)R##REG(DSTREG(op));    \
	COUNT_CYCLES(1);                                                                    \
}
RC_INLINE void r_movy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVY(A); }
RC_INLINE void r_movy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVY(B); }



/***************************************************************************
    PIXEL TRANSFER OPERATIONS
***************************************************************************/

#define PIXT_RI(R)                                  \
{                                                   \
	WPIXEL(R##REG(DSTREG(op)),R##REG(SRCREG(op)));  \
	COUNT_UNKNOWN_CYCLES(2);                        \
}
RC_INLINE void r_pixt_ri_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_RI(A); }
RC_INLINE void r_pixt_ri_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_RI(B); }

#define PIXT_RIXY(R)                                                                \
{                                                                                   \
	if (WINDOW_CHECKING() != 0)                                                      \
	{                                                                               \
		CLR_V();                                                                     \
		if (R##REG_X(DSTREG(op)) < WSTART_X() || R##REG_X(DSTREG(op)) > WEND_X() ||               \
			R##REG_Y(DSTREG(op)) < WSTART_Y() || R##REG_Y(DSTREG(op)) > WEND_Y())             \
		{                                                                           \
			SET_V_LOG(1);                                                          \
			goto skip;                                                              \
		}                                                                           \
		if (WINDOW_CHECKING() == 1) goto skip;                                       \
	}                                                                               \
	WPIXEL(DXYTOL(R##REG_XY(DSTREG(op))),R##REG(SRCREG(op)));                               \
skip:                                                                               \
	COUNT_UNKNOWN_CYCLES(4);                                                        \
}
RC_INLINE void r_pixt_rixy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_RIXY(A); }
RC_INLINE void r_pixt_rixy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_RIXY(B); }

#define PIXT_IR(R)                                  \
{                                                   \
	int32_t temp = RPIXEL(R##REG(SRCREG(op)));            \
	CLR_V();                                         \
	R##REG(DSTREG(op)) = temp;                          \
	SET_V_LOG(temp != 0);                          \
	COUNT_CYCLES(4);                                \
}
RC_INLINE void r_pixt_ir_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IR(A); }
RC_INLINE void r_pixt_ir_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IR(B); }

#define PIXT_II(R)                                  \
{                                                   \
	WPIXEL(R##REG(DSTREG(op)),RPIXEL(R##REG(SRCREG(op))));  \
	COUNT_UNKNOWN_CYCLES(4);                        \
}
RC_INLINE void r_pixt_ii_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_II(A); }
RC_INLINE void r_pixt_ii_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_II(B); }

#define PIXT_IXYR(R)                                \
{                                                   \
	int32_t temp = RPIXEL(SXYTOL(R##REG_XY(SRCREG(op)))); \
	CLR_V();                                         \
	R##REG(DSTREG(op)) = temp;                          \
	SET_V_LOG(temp != 0);                          \
	COUNT_CYCLES(6);                                \
}
RC_INLINE void r_pixt_ixyr_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IXYR(A); }
RC_INLINE void r_pixt_ixyr_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IXYR(B); }

#define PIXT_IXYIXY(R)                                                              \
{                                                                                   \
	if (WINDOW_CHECKING() != 0)                                                      \
	{                                                                               \
		CLR_V();                                                                     \
		if (R##REG_X(DSTREG(op)) < WSTART_X() || R##REG_X(DSTREG(op)) > WEND_X() ||               \
			R##REG_Y(DSTREG(op)) < WSTART_Y() || R##REG_Y(DSTREG(op)) > WEND_Y())             \
		{                                                                           \
			SET_V_LOG(1);                                                          \
			goto skip;                                                              \
		}                                                                           \
		if (WINDOW_CHECKING() == 1) goto skip;                                       \
	}                                                                               \
	WPIXEL(DXYTOL(R##REG_XY(DSTREG(op))),RPIXEL(SXYTOL(R##REG_XY(SRCREG(op)))));            \
skip:                                                                               \
	COUNT_UNKNOWN_CYCLES(7);                                                        \
}
RC_INLINE void r_pixt_ixyixy_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IXYIXY(A); }
RC_INLINE void r_pixt_ixyixy_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PIXT_IXYIXY(B); }

#define DRAV(R)                                                                     \
{                                                                                   \
	if (WINDOW_CHECKING() != 0)                                                      \
	{                                                                               \
		CLR_V();                                                                     \
		if (R##REG_X(DSTREG(op)) < WSTART_X() || R##REG_X(DSTREG(op)) > WEND_X() ||               \
			R##REG_Y(DSTREG(op)) < WSTART_Y() || R##REG_Y(DSTREG(op)) > WEND_Y())             \
		{                                                                           \
			SET_V_LOG(1);                                                          \
			goto skip;                                                              \
		}                                                                           \
		if (WINDOW_CHECKING() == 1) goto skip;                                       \
	}                                                                               \
	WPIXEL(DXYTOL(R##REG_XY(DSTREG(op))),COLOR1());                                      \
skip:                                                                               \
	R##REG_X(DSTREG(op)) += R##REG_X(SRCREG(op));                                           \
	R##REG_Y(DSTREG(op)) += R##REG_Y(SRCREG(op));                                           \
	COUNT_UNKNOWN_CYCLES(4);                                                        \
}
RC_INLINE void r_drav_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DRAV(A); }
RC_INLINE void r_drav_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DRAV(B); }



/***************************************************************************
    ARITHMETIC OPERATIONS
***************************************************************************/

#define ABS(R)                                              \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t r = 0 - *rd;                                      \
	CLR_NZV();                                               \
	if (r > 0) *rd = r;                                     \
	SET_NZ_VAL(r);                                         \
	SET_V_LOG(r == (int32_t)0x80000000);                     \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_abs_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ABS(A); }
RC_INLINE void r_abs_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ABS(B); }

#define ADD(R)                                              \
{                                                           \
	int32_t a = R##REG(SRCREG(op));                               \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t b = *rd;                                          \
	int32_t r = a + b;                                        \
	CLR_NCZV();                                              \
	*rd = r;                                                \
	SET_NZCV_ADD(a,b,r);                                    \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_add_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADD(A); }
RC_INLINE void r_add_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADD(B); }

#define ADDC(R)                                             \
{                                                           \
	/* I'm not sure to which side the carry is added to, should */  \
	/* verify it against the examples */                    \
	int32_t a = R##REG(SRCREG(op));                               \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t b = *rd;                                          \
	int32_t r = a + b + (C_FLAG() ? 1 : 0);                        \
	CLR_NCZV();                                              \
	*rd = r;                                                \
	SET_NZCV_ADD(a,b,r);                                    \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_addc_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDC(A); }
RC_INLINE void r_addc_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDC(B); }

#define ADDI_W(R)                                           \
{                                                           \
	int32_t a = PARAM_WORD();                              \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t b = *rd;                                          \
	int32_t r = a + b;                                        \
	CLR_NCZV();                                              \
	*rd = r;                                                \
	SET_NZCV_ADD(a,b,r);                                    \
	COUNT_CYCLES(2);                                        \
}
RC_INLINE void r_addi_w_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDI_W(A); }
RC_INLINE void r_addi_w_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDI_W(B); }

#define ADDI_L(R)                                           \
{                                                           \
	int32_t a = PARAM_LONG();                              \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t b = *rd;                                          \
	int32_t r = a + b;                                        \
	CLR_NCZV();                                              \
	*rd = r;                                                \
	SET_NZCV_ADD(a,b,r);                                    \
	COUNT_CYCLES(3);                                        \
}
RC_INLINE void r_addi_l_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDI_L(A); }
RC_INLINE void r_addi_l_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDI_L(B); }

#define ADDK(R)                                             \
{                                                           \
	int32_t a = fw_inc[PARAM_K(op)];                              \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t b = *rd;                                          \
	int32_t r = a + b;                                        \
	CLR_NCZV();                                              \
	*rd = r;                                                \
	SET_NZCV_ADD(a,b,r);                                    \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_addk_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDK(A); }
RC_INLINE void r_addk_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ADDK(B); }

#define AND(R)                                              \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	CLR_Z();                                                 \
	*rd &= R##REG(SRCREG(op));                                  \
	SET_Z_VAL(*rd);                                            \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_and_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; AND(A); }
RC_INLINE void r_and_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; AND(B); }

#define ANDI(R)                                             \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	CLR_Z();                                                 \
	*rd &= ~PARAM_LONG();                                \
	SET_Z_VAL(*rd);                                            \
	COUNT_CYCLES(3);                                        \
}
RC_INLINE void r_andi_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ANDI(A); }
RC_INLINE void r_andi_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ANDI(B); }

#define ANDN(R)                                             \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	CLR_Z();                                                 \
	*rd &= ~R##REG(SRCREG(op));                                 \
	SET_Z_VAL(*rd);                                            \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_andn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ANDN(A); }
RC_INLINE void r_andn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ANDN(B); }

#define BTST_K(R)                                           \
{                                                           \
	int bit = 31 - PARAM_K(op);                                 \
	CLR_Z();                                                 \
	if (bit <= 29)                                          \
		SET_Z_BIT_LO(~R##REG(DSTREG(op)), bit);                    \
	else                                                    \
		SET_Z_BIT_HI(~R##REG(DSTREG(op)), bit);                    \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_btst_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; BTST_K(A); }
RC_INLINE void r_btst_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; BTST_K(B); }

#define BTST_R(R)                                           \
{                                                           \
	int bit = R##REG(SRCREG(op)) & 0x1f;                        \
	CLR_Z();                                                 \
	if (bit <= 29)                                          \
		SET_Z_BIT_LO(~R##REG(DSTREG(op)), bit);                    \
	else                                                    \
		SET_Z_BIT_HI(~R##REG(DSTREG(op)), bit);                    \
	COUNT_CYCLES(2);                                        \
}
RC_INLINE void r_btst_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; BTST_R(A); }
RC_INLINE void r_btst_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; BTST_R(B); }

RC_INLINE void r_clrc(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	CLR_C();
	COUNT_CYCLES(1);
}

#define CMP(R)                                              \
{                                                           \
	int32_t *rs = &R##REG(SRCREG(op));                            \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t r = *rd - *rs;                                    \
	CLR_NCZV();                                              \
	SET_NZCV_SUB(*rd,*rs,r);                                \
	COUNT_CYCLES(1);                                        \
}
RC_INLINE void r_cmp_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMP(A); }
RC_INLINE void r_cmp_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMP(B); }

#define CMPI_W(R)                                           \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t t = (int16_t)~PARAM_WORD();                      \
	int32_t r = *rd - t;                                      \
	CLR_NCZV();                                              \
	SET_NZCV_SUB(*rd,t,r);                                  \
	COUNT_CYCLES(2);                                        \
}
RC_INLINE void r_cmpi_w_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMPI_W(A); }
RC_INLINE void r_cmpi_w_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMPI_W(B); }

#define CMPI_L(R)                                           \
{                                                           \
	int32_t *rd = &R##REG(DSTREG(op));                            \
	int32_t t = ~PARAM_LONG();                             \
	int32_t r = *rd - t;                                      \
	CLR_NCZV();                                              \
	SET_NZCV_SUB(*rd,t,r);                                  \
	COUNT_CYCLES(3);                                        \
}
RC_INLINE void r_cmpi_l_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMPI_L(A); }
RC_INLINE void r_cmpi_l_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CMPI_L(B); }

RC_INLINE void r_dint(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	m_st &= ~STBIT_IE;
	COUNT_CYCLES(3);
}

#define DIVS(R)                                             \
{                                                           \
	int32_t *rs  = &R##REG(SRCREG(op));                           \
	int32_t *rd1 = &R##REG(DSTREG(op));                           \
	CLR_NZV();                                               \
	if (!(DSTREG(op) & 1))                                      \
	{                                                       \
		if (!*rs)                                           \
		{                                                   \
			SET_V_LOG(1);                                  \
		}                                                   \
		else                                                \
		{                                                   \
			int32_t *rd2 = &R##REG(DSTREG(op)+1);                 \
			int64_t dividend = ((uint64_t)*rd1 << 32) | (uint32_t)*rd2; \
			int64_t quotient = dividend / *rs;                \
			int32_t remainder = dividend % *rs;               \
			if ((int64_t)(int32_t)quotient != quotient)     \
			{                                               \
				SET_V_LOG(1);                              \
			}                                               \
			else                                            \
			{                                               \
				*rd1 = quotient;                            \
				*rd2 = remainder;                           \
				SET_NZ_VAL(*rd1);                          \
			}                                               \
		}                                                   \
		COUNT_CYCLES(40);                                   \
	}                                                       \
	else                                                    \
	{                                                       \
		if (!*rs)                                           \
		{                                                   \
			SET_V_LOG(1);                                  \
		}                                                   \
		else                                                \
		{                                                   \
			*rd1 /= *rs;                                    \
			SET_NZ_VAL(*rd1);                              \
		}                                                   \
		COUNT_CYCLES(39);                                   \
	}                                                       \
}
RC_INLINE void r_divs_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DIVS(A); }
RC_INLINE void r_divs_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DIVS(B); }

#define DIVU(R)                                             \
{                                                           \
	int32_t *rs  = &R##REG(SRCREG(op));                           \
	int32_t *rd1 = &R##REG(DSTREG(op));                           \
	CLR_ZV();                                                    \
	if (!(DSTREG(op) & 1))                                      \
	{                                                       \
		if (!*rs)                                           \
		{                                                   \
			SET_V_LOG(1);                                  \
		}                                                   \
		else                                                \
		{                                                   \
			int32_t *rd2 = &R##REG(DSTREG(op)+1);                 \
			uint64_t dividend  = ((uint64_t)*rd1 << 32) | (uint32_t)*rd2; \
			uint64_t quotient  = dividend / (uint32_t)*rs;      \
			uint32_t remainder = dividend % (uint32_t)*rs;      \
			if (quotient > 0xffffffff)                      \
			{                                               \
				SET_V_LOG(1);                              \
			}                                               \
			else                                            \
			{                                               \
				*rd1 = quotient;                            \
				*rd2 = remainder;                           \
				SET_Z_VAL(*rd1);                           \
			}                                               \
		}                                                   \
	}                                                       \
	else                                                    \
	{                                                       \
		if (!*rs)                                           \
		{                                                   \
			SET_V_LOG(1);                                  \
		}                                                   \
		else                                                \
		{                                                   \
			*rd1 = (uint32_t)*rd1 / (uint32_t)*rs;              \
			SET_Z_VAL(*rd1);                               \
		}                                                   \
	}                                                       \
	COUNT_CYCLES(37);                                       \
}
RC_INLINE void r_divu_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DIVU(A); }
RC_INLINE void r_divu_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DIVU(B); }

RC_INLINE void r_eint(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	m_st |= STBIT_IE;
	check_interrupt();
	COUNT_CYCLES(3);
}

#define EXGF(F,R)                                               \
{                                                               \
	uint8_t shift = F ? 6 : 0;                                    \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	uint32_t temp = (m_st >> shift) & 0x3f;                    \
	m_st &= ~(0x3f << shift);                                \
	m_st |= (*rd & 0x3f) << shift;                           \
	*rd = temp;                                                 \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_exgf0_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGF(0,A); }
RC_INLINE void r_exgf0_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGF(0,B); }
RC_INLINE void r_exgf1_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGF(1,A); }
RC_INLINE void r_exgf1_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGF(1,B); }

#define LMO(R)                                                  \
{                                                               \
	uint32_t res = 0;                                             \
	uint32_t rs  = R##REG(SRCREG(op));                                \
		int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	SET_Z_VAL(rs);                                             \
	if (rs)                                                     \
	{                                                           \
		while (!(rs & 0x80000000))                              \
		{                                                       \
			res++;                                              \
			rs <<= 1;                                           \
		}                                                       \
	}                                                           \
	*rd = res;                                                  \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_lmo_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; LMO(A); }
RC_INLINE void r_lmo_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; LMO(B); }

#define MMFM(R)                                                 \
{                                                               \
	int32_t i;                                                    \
	uint16_t l = (uint16_t) PARAM_WORD();                        \
	COUNT_CYCLES(3);                                            \
	{                                                           \
		int32_t rd = DSTREG(op);                                      \
		for (i = 15; i >= 0 ; i--)                              \
		{                                                       \
			if (l & 0x8000)                                     \
			{                                                   \
				R##REG(i) = RLONG(R##REG(rd));                 \
				R##REG(rd) += 0x20;                             \
				COUNT_CYCLES(4);                                \
			}                                                   \
			l <<= 1;                                            \
		}                                                       \
	}                                                           \
}
RC_INLINE void r_mmfm_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MMFM(A); }
RC_INLINE void r_mmfm_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MMFM(B); }

#define MMTM(R)                                                 \
{                                                               \
	uint32_t i;                                                   \
	uint16_t l = (uint16_t) PARAM_WORD();                        \
	COUNT_CYCLES(2);                                            \
	{                                                           \
		int32_t rd = DSTREG(op);                                      \
		if (m_is_34020)                                      \
		{                                                       \
			CLR_N();                                             \
			SET_N_VAL(R##REG(rd) ^ 0x80000000);                    \
		}                                                       \
		for (i = 0; i  < 16; i++)                               \
		{                                                       \
			if (l & 0x8000)                                     \
			{                                                   \
				R##REG(rd) -= 0x20;                             \
				WLONG(R##REG(rd),R##REG(i));                   \
				COUNT_CYCLES(4);                                \
			}                                                   \
			l <<= 1;                                            \
		}                                                       \
	}                                                           \
}
RC_INLINE void r_mmtm_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MMTM(A); }
RC_INLINE void r_mmtm_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MMTM(B); }

#define MODS(R)                                                 \
{                                                               \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	if (*rs != 0)                                               \
	{                                                           \
		*rd %= *rs;                                             \
		SET_NZ_VAL(*rd);                                       \
	}                                                           \
	else                                                        \
		SET_V_LOG(1);                                          \
	COUNT_CYCLES(40);                                           \
}
RC_INLINE void r_mods_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MODS(A); }
RC_INLINE void r_mods_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MODS(B); }

#define MODU(R)                                                 \
{                                                               \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_ZV();                                                        \
	if (*rs != 0)                                               \
	{                                                           \
		*rd = (uint32_t)*rd % (uint32_t)*rs;                        \
		SET_Z_VAL(*rd);                                            \
	}                                                           \
	else                                                        \
		SET_V_LOG(1);                                          \
	COUNT_CYCLES(35);                                           \
}
RC_INLINE void r_modu_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MODU(A); }
RC_INLINE void r_modu_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MODU(B); }

#define MPYS(R)                                                 \
{                                                               \
	int32_t *rd1 = &R##REG(DSTREG(op));                               \
	int32_t m1 = R##REG(SRCREG(op));                                  \
	int64_t product;                                              \
																\
	SEXTEND(m1, FW(1));                                         \
	CLR_NZ();                                                        \
	product = mul_32x32(m1, *rd1);                          \
	SET_Z_LOG(product == 0);                                   \
	SET_N_BIT(product >> 32, 31);                              \
																\
	*rd1             = (int32_t)(product >> 32);                \
	R##REG(DSTREG(op)|1) = product & 0xffffffff;                \
																\
	COUNT_CYCLES(20);                                           \
}
RC_INLINE void r_mpys_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MPYS(A); }
RC_INLINE void r_mpys_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MPYS(B); }

#define MPYU(R)                                                 \
{                                                               \
	int32_t *rd1 = &R##REG(DSTREG(op));                               \
	uint32_t m1 = R##REG(SRCREG(op));                                 \
	uint64_t product;                                             \
																\
	ZEXTEND(m1, FW(1));                                         \
	CLR_Z();                                                     \
	product = mulu_32x32(m1, *rd1);                     \
	SET_Z_LOG(product == 0);                                   \
																\
	*rd1             = (int32_t)(product >> 32);                \
	R##REG(DSTREG(op)|1) = product & 0xffffffff;                \
																\
	COUNT_CYCLES(21);                                           \
}
RC_INLINE void r_mpyu_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MPYU(A); }
RC_INLINE void r_mpyu_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MPYU(B); }

#define NEG(R)                                                  \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t r = 0 - *rd;                                          \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(0,*rd,r);                                      \
	*rd = r;                                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_neg_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NEG(A); }
RC_INLINE void r_neg_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NEG(B); }

#define NEGB(R)                                                 \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t t = *rd + (C_FLAG() ? 1 : 0);                          \
	int32_t r = 0 - t;                                            \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(0,t,r);                                        \
	*rd = r;                                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_negb_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NEGB(A); }
RC_INLINE void r_negb_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NEGB(B); }

RC_INLINE void r_nop(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	COUNT_CYCLES(1);
}

#define NOT(R)                                                  \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	*rd = ~(*rd);                                               \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_not_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NOT(A); }
RC_INLINE void r_not_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; NOT(B); }

#define OR(R)                                                   \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	*rd |= R##REG(SRCREG(op));                                      \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_or_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; OR(A); }
RC_INLINE void r_or_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; OR(B); }

#define ORI(R)                                                  \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	*rd |= PARAM_LONG();                                     \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_ori_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ORI(A); }
RC_INLINE void r_ori_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ORI(B); }

RC_INLINE void r_setc(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	SET_C_LOG(1);
	COUNT_CYCLES(1);
}

#define SETF(F)                                                 \
{                                                               \
	uint8_t shift = F ? 6 : 0;                                    \
	m_st &= ~(0x3f << shift);                                \
	m_st |= (op & 0x3f) << shift;                        \
	COUNT_CYCLES(1+F);                                          \
}
RC_INLINE void r_setf0(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SETF(0); }
RC_INLINE void r_setf1(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SETF(1); }

#define SEXT(F,R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZ();                                                        \
	SEXTEND(*rd,FW(F));                                         \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_sext0_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SEXT(0,A); }
RC_INLINE void r_sext0_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SEXT(0,B); }
RC_INLINE void r_sext1_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SEXT(1,A); }
RC_INLINE void r_sext1_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SEXT(1,B); }

#define RL(R,K)                                                 \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t res = *rd;                                            \
	int32_t k = (K);                                              \
	CLR_CZ();                                                        \
	if (k)                                                      \
	{                                                           \
		res<<=(k-1);                                            \
		SET_C_BIT_HI(res, 31);                                 \
		res<<=1;                                                \
		res |= (((uint32_t)*rd)>>((-k)&0x1f));                    \
		*rd = res;                                              \
	}                                                           \
	SET_Z_VAL(res);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_rl_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; RL(A,PARAM_K(op)); }
RC_INLINE void r_rl_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; RL(B,PARAM_K(op)); }
RC_INLINE void r_rl_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; RL(A,AREG(SRCREG(op))&0x1f); }
RC_INLINE void r_rl_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; RL(B,BREG(SRCREG(op))&0x1f); }

#define SLA(R,K)                                                \
{                                                               \
		int32_t *rd = &R##REG(DSTREG(op));                                \
	uint32_t res = *rd;                                           \
		int32_t k = K;                                                \
	CLR_NCZV();                                                  \
	if (k)                                                      \
	{                                                           \
		uint32_t mask = (0xffffffff<<(31-k))&0x7fffffff;          \
		uint32_t res2 = SIGN(res) ? res^mask : res;               \
		SET_V_LOG((res2 & mask) != 0);                         \
																\
		res<<=(k-1);                                            \
		SET_C_BIT_HI(res, 31);                                 \
		res<<=1;                                                \
		*rd = res;                                              \
	}                                                           \
	SET_NZ_VAL(res);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_sla_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLA(A,PARAM_K(op)); }
RC_INLINE void r_sla_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLA(B,PARAM_K(op)); }
RC_INLINE void r_sla_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLA(A,AREG(SRCREG(op))&0x1f); }
RC_INLINE void r_sla_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLA(B,BREG(SRCREG(op))&0x1f); }

#define SLL(R,K)                                                \
{                                                               \
		int32_t *rd = &R##REG(DSTREG(op));                                \
	uint32_t res = *rd;                                           \
		int32_t k = K;                                                \
	CLR_CZ();                                                        \
	if (k)                                                      \
	{                                                           \
		res<<=(k-1);                                            \
		SET_C_BIT_HI(res, 31);                                 \
		res<<=1;                                                \
		*rd = res;                                              \
	}                                                           \
	SET_Z_VAL(res);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_sll_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLL(A,PARAM_K(op)); }
RC_INLINE void r_sll_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLL(B,PARAM_K(op)); }
RC_INLINE void r_sll_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLL(A,AREG(SRCREG(op))&0x1f); }
RC_INLINE void r_sll_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SLL(B,BREG(SRCREG(op))&0x1f); }

#define SRA(R,K)                                                \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t res = *rd;                                            \
	int32_t k = (-(K)) & 0x1f;                                    \
	CLR_NCZ();                                                   \
	if (k)                                                      \
	{                                                           \
		res>>=(k-1);                                            \
		SET_C_BIT_LO(res, 0);                                  \
		res>>=1;                                                \
		*rd = res;                                              \
	}                                                           \
	SET_NZ_VAL(res);                                           \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_sra_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRA(A,PARAM_K(op)); }
RC_INLINE void r_sra_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRA(B,PARAM_K(op)); }
RC_INLINE void r_sra_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRA(A,AREG(SRCREG(op))); }
RC_INLINE void r_sra_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRA(B,BREG(SRCREG(op))); }

#define SRL(R,K)                                                \
{                                                               \
		int32_t *rd = &R##REG(DSTREG(op));                                \
	uint32_t res = *rd;                                           \
		int32_t k = (-(K)) & 0x1f;                                    \
	CLR_CZ();                                                        \
	if (k)                                                      \
	{                                                           \
		res>>=(k-1);                                            \
		SET_C_BIT_LO(res, 0);                                  \
		res>>=1;                                                \
		*rd = res;                                              \
	}                                                           \
	SET_Z_VAL(res);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_srl_k_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRL(A,PARAM_K(op)); }
RC_INLINE void r_srl_k_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRL(B,PARAM_K(op)); }
RC_INLINE void r_srl_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRL(A,AREG(SRCREG(op))); }
RC_INLINE void r_srl_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SRL(B,BREG(SRCREG(op))); }

#define SUB(R)                                                  \
{                                                               \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t r = *rd - *rs;                                        \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(*rd,*rs,r);                                    \
	*rd = r;                                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_sub_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUB(A); }
RC_INLINE void r_sub_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUB(B); }

#define SUBB(R)                                                 \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t t = R##REG(SRCREG(op));                                   \
	int32_t r = *rd - t - (C_FLAG() ? 1 : 0);                      \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(*rd,t,r);                                      \
	*rd = r;                                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_subb_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBB(A); }
RC_INLINE void r_subb_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBB(B); }

#define SUBI_W(R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t r;                                                    \
	int32_t t = ~PARAM_WORD();                                 \
	CLR_NCZV();                                                  \
	r = *rd - t;                                                \
	SET_NZCV_SUB(*rd,t,r);                                      \
	*rd = r;                                                    \
	COUNT_CYCLES(2);                                            \
}
RC_INLINE void r_subi_w_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBI_W(A); }
RC_INLINE void r_subi_w_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBI_W(B); }

#define SUBI_L(R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t t = ~PARAM_LONG();                                 \
	int32_t r = *rd - t;                                          \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(*rd,t,r);                                      \
	*rd = r;                                                    \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_subi_l_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBI_L(A); }
RC_INLINE void r_subi_l_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBI_L(B); }

#define SUBK(R)                                                 \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t t = fw_inc[PARAM_K(op)];                                  \
	int32_t r = *rd - t;                                          \
	CLR_NCZV();                                                  \
	SET_NZCV_SUB(*rd,t,r);                                      \
	*rd = r;                                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_subk_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBK(A); }
RC_INLINE void r_subk_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; SUBK(B); }

#define XOR(R)                                                  \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	*rd ^= R##REG(SRCREG(op));                                      \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_xor_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; XOR(A); }
RC_INLINE void r_xor_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; XOR(B); }

#define XORI(R)                                                 \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	*rd ^= PARAM_LONG();                                     \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_xori_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; XORI(A); }
RC_INLINE void r_xori_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; XORI(B); }

#define ZEXT(F,R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_Z();                                                     \
	ZEXTEND(*rd,FW(F));                                         \
	SET_Z_VAL(*rd);                                                \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_zext0_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ZEXT(0,A); }
RC_INLINE void r_zext0_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ZEXT(0,B); }
RC_INLINE void r_zext1_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ZEXT(1,A); }
RC_INLINE void r_zext1_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; ZEXT(1,B); }



/***************************************************************************
    MOVE INSTRUCTIONS
***************************************************************************/

#define MOVI_W(R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd=PARAM_WORD();                                        \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(2);                                            \
}
RC_INLINE void r_movi_w_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVI_W(A); }
RC_INLINE void r_movi_w_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVI_W(B); }

#define MOVI_L(R)                                               \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd=PARAM_LONG();                                        \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_movi_l_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVI_L(A); }
RC_INLINE void r_movi_l_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVI_L(B); }

#define MOVK(R)                                                 \
{                                                               \
	int32_t k = PARAM_K(op); if (!k) k = 32;                          \
	R##REG(DSTREG(op)) = k;                                         \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_movk_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVK(A); }
RC_INLINE void r_movk_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVK(B); }

#define MOVB_RN(R)                                              \
{                                                               \
	WBYTE(R##REG(DSTREG(op)),R##REG(SRCREG(op)));                      \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_movb_rn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_RN(A); }
RC_INLINE void r_movb_rn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_RN(B); }

#define MOVB_NR(R)                                              \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd = (int8_t)RBYTE(R##REG(SRCREG(op)));                     \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_movb_nr_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NR(A); }
RC_INLINE void r_movb_nr_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NR(B); }

#define MOVB_NN(R)                                              \
{                                                               \
	WBYTE(R##REG(DSTREG(op)),(uint32_t)(uint8_t)RBYTE(R##REG(SRCREG(op))));\
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_movb_nn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NN(A); }
RC_INLINE void r_movb_nn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NN(B); }

#define MOVB_R_NO(R)                                            \
{                                                               \
	int32_t o = PARAM_WORD();                                  \
	WBYTE(R##REG(DSTREG(op))+o,R##REG(SRCREG(op)));                        \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_movb_r_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_R_NO(A); }
RC_INLINE void r_movb_r_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_R_NO(B); }

#define MOVB_NO_R(R)                                            \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t o = PARAM_WORD();                                  \
	CLR_NZV();                                                   \
	*rd = (int8_t)RBYTE(R##REG(SRCREG(op))+o);                   \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_movb_no_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NO_R(A); }
RC_INLINE void r_movb_no_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NO_R(B); }

#define MOVB_NO_NO(R)                                           \
{                                                               \
	int32_t o1 = PARAM_WORD();                                 \
	int32_t o2 = PARAM_WORD();                                 \
	WBYTE(R##REG(DSTREG(op))+o2,(uint32_t)(uint8_t)RBYTE(R##REG(SRCREG(op))+o1)); \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_movb_no_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NO_NO(A); }
RC_INLINE void r_movb_no_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_NO_NO(B); }

#define MOVB_RA(R)                                              \
{                                                               \
	WBYTE(PARAM_LONG(),R##REG(DSTREG(op)));                     \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_movb_ra_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_RA(A); }
RC_INLINE void r_movb_ra_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_RA(B); }

#define MOVB_AR(R)                                              \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd = (int8_t)RBYTE(PARAM_LONG());                    \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_movb_ar_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_AR(A); }
RC_INLINE void r_movb_ar_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVB_AR(B); }

RC_INLINE void r_movb_aa(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	uint32_t bitaddrs=PARAM_LONG();
	WBYTE(PARAM_LONG(),(uint32_t)(uint8_t)RBYTE(bitaddrs));
	COUNT_CYCLES(6);
}

#define MOVE_RR(RS,RD)                                          \
{                                                               \
	int32_t *rd = &RD##REG(DSTREG(op));                               \
	CLR_NZV();                                                   \
	*rd = RS##REG(SRCREG(op));                                      \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_move_rr_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RR(A,A); }
RC_INLINE void r_move_rr_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RR(B,B); }
RC_INLINE void r_move_rr_ax(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RR(A,B); }
RC_INLINE void r_move_rr_bx(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RR(B,A); }

#define MOVE_RN(F,R)                                            \
{                                                               \
	WFIELD##F(R##REG(DSTREG(op)),R##REG(SRCREG(op)));                   \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_move0_rn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RN(0,A); }
RC_INLINE void r_move0_rn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RN(0,B); }
RC_INLINE void r_move1_rn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RN(1,A); }
RC_INLINE void r_move1_rn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RN(1,B); }

#define MOVE_R_DN(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	*rd-=fw_inc[FW(F)];                                         \
	WFIELD##F(*rd,R##REG(SRCREG(op)));                              \
	COUNT_CYCLES(2);                                            \
}
RC_INLINE void r_move0_r_dn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_DN(0,A); }
RC_INLINE void r_move0_r_dn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_DN(0,B); }
RC_INLINE void r_move1_r_dn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_DN(1,A); }
RC_INLINE void r_move1_r_dn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_DN(1,B); }

#define MOVE_R_NI(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	WFIELD##F(*rd,R##REG(SRCREG(op)));                              \
	*rd+=fw_inc[FW(F)];                                         \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_move0_r_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NI(0,A); }
RC_INLINE void r_move0_r_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NI(0,B); }
RC_INLINE void r_move1_r_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NI(1,A); }
RC_INLINE void r_move1_r_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NI(1,B); }

#define MOVE_NR(F,R)                                            \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd = RFIELD##F(R##REG(SRCREG(op)));                            \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_move0_nr_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NR(0,A); }
RC_INLINE void r_move0_nr_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NR(0,B); }
RC_INLINE void r_move1_nr_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NR(1,A); }
RC_INLINE void r_move1_nr_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NR(1,B); }

#define MOVE_DN_R(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	CLR_NZV();                                                   \
	*rs-=fw_inc[FW(F)];                                         \
	*rd = RFIELD##F(*rs);                                       \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(4);                                            \
}
RC_INLINE void r_move0_dn_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_R(0,A); }
RC_INLINE void r_move0_dn_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_R(0,B); }
RC_INLINE void r_move1_dn_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_R(1,A); }
RC_INLINE void r_move1_dn_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_R(1,B); }

#define MOVE_NI_R(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t data = RFIELD##F(*rs);                                \
	CLR_NZV();                                                   \
	*rs+=fw_inc[FW(F)];                                         \
	*rd = data;                                                 \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_move0_ni_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_R(0,A); }
RC_INLINE void r_move0_ni_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_R(0,B); }
RC_INLINE void r_move1_ni_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_R(1,A); }
RC_INLINE void r_move1_ni_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_R(1,B); }

#define MOVE_NN(F,R)                                            \
{                                                               \
	WFIELD##F(R##REG(DSTREG(op)),RFIELD##F(R##REG(SRCREG(op))));        \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_move0_nn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NN(0,A); }
RC_INLINE void r_move0_nn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NN(0,B); }
RC_INLINE void r_move1_nn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NN(1,A); }
RC_INLINE void r_move1_nn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NN(1,B); }

#define MOVE_DN_DN(F,R)                                         \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t data;                                                 \
	*rs-=fw_inc[FW(F)];                                         \
	data = RFIELD##F(*rs);                                      \
	*rd-=fw_inc[FW(F)];                                         \
	WFIELD##F(*rd,data);                                        \
	COUNT_CYCLES(4);                                            \
}
RC_INLINE void r_move0_dn_dn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_DN(0,A); }
RC_INLINE void r_move0_dn_dn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_DN(0,B); }
RC_INLINE void r_move1_dn_dn_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_DN(1,A); }
RC_INLINE void r_move1_dn_dn_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_DN_DN(1,B); }

#define MOVE_NI_NI(F,R)                                         \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t *rs = &R##REG(SRCREG(op));                                \
	int32_t data = RFIELD##F(*rs);                                \
	*rs+=fw_inc[FW(F)];                                         \
	WFIELD##F(*rd,data);                                        \
	*rd+=fw_inc[FW(F)];                                         \
	COUNT_CYCLES(4);                                            \
}
RC_INLINE void r_move0_ni_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_NI(0,A); }
RC_INLINE void r_move0_ni_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_NI(0,B); }
RC_INLINE void r_move1_ni_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_NI(1,A); }
RC_INLINE void r_move1_ni_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NI_NI(1,B); }

#define MOVE_R_NO(F,R)                                          \
{                                                               \
	int32_t o = PARAM_WORD();                                  \
	WFIELD##F(R##REG(DSTREG(op))+o,R##REG(SRCREG(op)));                 \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_move0_r_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NO(0,A); }
RC_INLINE void r_move0_r_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NO(0,B); }
RC_INLINE void r_move1_r_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NO(1,A); }
RC_INLINE void r_move1_r_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_R_NO(1,B); }

#define MOVE_NO_R(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t o = PARAM_WORD();                                  \
	CLR_NZV();                                                   \
	*rd = RFIELD##F(R##REG(SRCREG(op))+o);                          \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_move0_no_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_R(0,A); }
RC_INLINE void r_move0_no_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_R(0,B); }
RC_INLINE void r_move1_no_r_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_R(1,A); }
RC_INLINE void r_move1_no_r_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_R(1,B); }

#define MOVE_NO_NI(F,R)                                         \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t o = PARAM_WORD();                                  \
	int32_t data = RFIELD##F(R##REG(SRCREG(op))+o);                   \
	WFIELD##F(*rd,data);                                        \
	*rd+=fw_inc[FW(F)];                                         \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_move0_no_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NI(0,A); }
RC_INLINE void r_move0_no_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NI(0,B); }
RC_INLINE void r_move1_no_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NI(1,A); }
RC_INLINE void r_move1_no_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NI(1,B); }

#define MOVE_NO_NO(F,R)                                         \
{                                                               \
	int32_t o1 = PARAM_WORD();                                 \
	int32_t o2 = PARAM_WORD();                                 \
	int32_t data = RFIELD##F(R##REG(SRCREG(op))+o1);                  \
	WFIELD##F(R##REG(DSTREG(op))+o2,data);                          \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_move0_no_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NO(0,A); }
RC_INLINE void r_move0_no_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NO(0,B); }
// T2 (LA4) freeze after the film clips: 0xffce64f0 hands a 16-bit palette slot to the waiting
// process with a 32-bit move, dragging along the uninitialised word next to it. The palette
// fader at 0xffda43c0 then indexes far outside its table and never ends. Keep only the slot.
#define T2_FILM_SLOT_FIX(v)  (m_ppc == 0xffce64f0u ? ((v) & 0xffffu) : (v))
RC_INLINE void r_move1_no_no_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; int32_t o1 = PARAM_WORD(); int32_t o2 = PARAM_WORD(); uint32_t data = RFIELD1(AREG(SRCREG(op))+o1); data = T2_FILM_SLOT_FIX(data); WFIELD1(AREG(DSTREG(op))+o2,data); COUNT_CYCLES(5); }
RC_INLINE void r_move1_no_no_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_NO_NO(1,B); }

#define MOVE_RA(F,R)                                            \
{                                                               \
	WFIELD##F(PARAM_LONG(),R##REG(DSTREG(op)));                  \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_move0_ra_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RA(0,A); }
RC_INLINE void r_move0_ra_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RA(0,B); }
RC_INLINE void r_move1_ra_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RA(1,A); }
RC_INLINE void r_move1_ra_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_RA(1,B); }

#define MOVE_AR(F,R)                                            \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	CLR_NZV();                                                   \
	*rd = RFIELD##F(PARAM_LONG());                           \
	SET_NZ_VAL(*rd);                                           \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_move0_ar_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AR(0,A); }
RC_INLINE void r_move0_ar_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AR(0,B); }
RC_INLINE void r_move1_ar_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AR(1,A); }
RC_INLINE void r_move1_ar_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AR(1,B); }

#define MOVE_A_NI(F,R)                                          \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	WFIELD##F(*rd,RFIELD##F(PARAM_LONG()));                  \
	*rd+=fw_inc[FW(F)];                                         \
	COUNT_CYCLES(5);                                            \
}
RC_INLINE void r_move0_a_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_A_NI(0,A); }
RC_INLINE void r_move0_a_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_A_NI(0,B); }
RC_INLINE void r_move1_a_ni_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_A_NI(1,A); }
RC_INLINE void r_move1_a_ni_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_A_NI(1,B); }

#define MOVE_AA(F)                                              \
{                                                               \
	uint32_t bitaddrs=PARAM_LONG();                            \
	WFIELD##F(PARAM_LONG(),RFIELD##F(bitaddrs));             \
	COUNT_CYCLES(7);                                            \
}
RC_INLINE void r_move0_aa(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AA(0); }
RC_INLINE void r_move1_aa(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; MOVE_AA(1); }



/***************************************************************************
    PROGRAM CONTROL INSTRUCTIONS
***************************************************************************/

#define CALL(R)                                                 \
{                                                               \
	PUSH(m_pc);                                                 \
	m_pc = R##REG(DSTREG(op));                                       \
	CORRECT_ODD_PC("CALL");                                     \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_call_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CALL(A); }
RC_INLINE void r_call_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; CALL(B); }

RC_INLINE void r_callr(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	PUSH(m_pc+0x10);
	m_pc += (PARAM_WORD_NO_INC()<<4)+0x10;
	COUNT_CYCLES(3);
}

RC_INLINE void r_calla(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	PUSH(m_pc+0x20);
	m_pc = PARAM_LONG_NO_INC();
	CORRECT_ODD_PC("CALLA");
	COUNT_CYCLES(4);
}

#define DSJ(R)                                                  \
{                                                               \
	if (--R##REG(DSTREG(op)))                                       \
	{                                                           \
		m_pc += (PARAM_WORD_NO_INC()<<4)+0x10;                    \
		COUNT_CYCLES(3);                                        \
	}                                                           \
	else                                                        \
	{                                                           \
		SKIP_WORD();                                             \
		COUNT_CYCLES(2);                                        \
	}                                                           \
}
RC_INLINE void r_dsj_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJ(A); }
RC_INLINE void r_dsj_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJ(B); }

#define DSJEQ(R)                                                \
{                                                               \
	if (Z_FLAG())                                                    \
	{                                                           \
		if (--R##REG(DSTREG(op)))                                   \
		{                                                       \
			m_pc += (PARAM_WORD_NO_INC()<<4)+0x10;                \
			COUNT_CYCLES(3);                                    \
		}                                                       \
		else                                                    \
		{                                                       \
			SKIP_WORD();                                         \
			COUNT_CYCLES(2);                                    \
		}                                                       \
	}                                                           \
	else                                                        \
	{                                                           \
		SKIP_WORD();                                             \
		COUNT_CYCLES(2);                                        \
	}                                                           \
}
RC_INLINE void r_dsjeq_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJEQ(A); }
RC_INLINE void r_dsjeq_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJEQ(B); }

#define DSJNE(R)                                                \
{                                                               \
	if (!Z_FLAG())                                               \
	{                                                           \
		if (--R##REG(DSTREG(op)))                                   \
		{                                                       \
			m_pc += (PARAM_WORD_NO_INC()<<4)+0x10;                \
			COUNT_CYCLES(3);                                    \
		}                                                       \
		else                                                    \
		{                                                       \
			SKIP_WORD();                                         \
			COUNT_CYCLES(2);                                    \
		}                                                       \
	}                                                           \
	else                                                        \
	{                                                           \
		SKIP_WORD();                                             \
		COUNT_CYCLES(2);                                        \
	}                                                           \
}
RC_INLINE void r_dsjne_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJNE(A); }
RC_INLINE void r_dsjne_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJNE(B); }

#define DSJS(R)                                                 \
{                                                               \
	if (op & 0x0400)                                        \
	{                                                           \
		if (--R##REG(DSTREG(op)))                                   \
		{                                                       \
			m_pc -= ((PARAM_K(op))<<4);                              \
			COUNT_CYCLES(2);                                    \
		}                                                       \
		else                                                    \
			COUNT_CYCLES(3);                                    \
	}                                                           \
	else                                                        \
	{                                                           \
		if (--R##REG(DSTREG(op)))                                   \
		{                                                       \
			m_pc += ((PARAM_K(op))<<4);                              \
			COUNT_CYCLES(2);                                    \
		}                                                       \
		else                                                    \
			COUNT_CYCLES(3);                                    \
	}                                                           \
}
RC_INLINE void r_dsjs_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJS(A); }
RC_INLINE void r_dsjs_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; DSJS(B); }

RC_INLINE void r_emu(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	/* in RUN state, this instruction is a NOP */
	COUNT_CYCLES(6);
}

#define EXGPC(R)                                                \
{                                                               \
	int32_t *rd = &R##REG(DSTREG(op));                                \
	int32_t temppc = *rd;                                         \
	*rd = m_pc;                                                  \
	m_pc = temppc;                                               \
	CORRECT_ODD_PC("EXGPC");                                    \
	COUNT_CYCLES(2);                                            \
}
RC_INLINE void r_exgpc_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGPC(A); }
RC_INLINE void r_exgpc_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; EXGPC(B); }

#define GETPC(R)                                                \
{                                                               \
	R##REG(DSTREG(op)) = m_pc;                                       \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_getpc_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; GETPC(A); }
RC_INLINE void r_getpc_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; GETPC(B); }

#define GETST(R)                                                \
{                                                               \
	R##REG(DSTREG(op)) = m_st;                               \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_getst_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; GETST(A); }
RC_INLINE void r_getst_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; GETST(B); }

#define j_xx_8(TAKE)                                            \
{                                                               \
	if (DSTREG(op))                                                 \
	{                                                           \
		if (TAKE)                                               \
		{                                                       \
			m_pc += (PARAM_REL8(op) << 4);                           \
			COUNT_CYCLES(2);                                    \
		}                                                       \
		else                                                    \
			COUNT_CYCLES(1);                                    \
	}                                                           \
	else                                                        \
	{                                                           \
		if (TAKE)                                               \
		{                                                       \
			m_pc = PARAM_LONG_NO_INC();                       \
			CORRECT_ODD_PC("J_XX_8");                           \
			COUNT_CYCLES(3);                                    \
		}                                                       \
		else                                                    \
		{                                                       \
			SKIP_LONG();                                         \
			COUNT_CYCLES(4);                                    \
		}                                                       \
	}                                                           \
}

#define j_xx_0(TAKE)                                            \
{                                                               \
	if (DSTREG(op))                                             \
	{                                                           \
		if (TAKE)                                               \
		{                                                       \
			m_pc += (PARAM_REL8(op) << 4);                           \
			COUNT_CYCLES(2);                                    \
		}                                                       \
		else                                                    \
			COUNT_CYCLES(1);                                    \
	}                                                           \
	else                                                        \
	{                                                           \
		if (TAKE)                                               \
		{                                                       \
			m_pc += (PARAM_WORD_NO_INC()<<4)+0x10;                \
			COUNT_CYCLES(3);                                    \
		}                                                       \
		else                                                    \
		{                                                       \
			SKIP_WORD();                                         \
			COUNT_CYCLES(2);                                    \
		}                                                       \
	}                                                           \
}

#define j_xx_x(TAKE)                                            \
{                                                               \
	if (TAKE)                                                   \
	{                                                           \
		m_pc += (PARAM_REL8(op) << 4);                               \
		COUNT_CYCLES(2);                                        \
	}                                                           \
	else                                                        \
		COUNT_CYCLES(1);                                        \
}

RC_INLINE void r_j_UC_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(1);
}
RC_INLINE void r_j_UC_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(1);
}
RC_INLINE void r_j_UC_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(1);
}
RC_INLINE void r_j_P_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!N_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_P_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!N_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_P_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!N_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_LS_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(C_FLAG() || Z_FLAG());
}
RC_INLINE void r_j_LS_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(C_FLAG() || Z_FLAG());
}
RC_INLINE void r_j_LS_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(C_FLAG() || Z_FLAG());
}
RC_INLINE void r_j_HI_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!C_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_HI_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!C_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_HI_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!C_FLAG() && !Z_FLAG());
}
RC_INLINE void r_j_LT_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()));
}
RC_INLINE void r_j_LT_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()));
}
RC_INLINE void r_j_LT_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()));
}
RC_INLINE void r_j_GE_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0((N_FLAG() && V_FLAG()) || (!N_FLAG() && !V_FLAG()));
}
RC_INLINE void r_j_GE_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8((N_FLAG() && V_FLAG()) || (!N_FLAG() && !V_FLAG()));
}
RC_INLINE void r_j_GE_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x((N_FLAG() && V_FLAG()) || (!N_FLAG() && !V_FLAG()));
}
RC_INLINE void r_j_LE_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()) || Z_FLAG());
}
RC_INLINE void r_j_LE_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()) || Z_FLAG());
}
RC_INLINE void r_j_LE_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x((N_FLAG() && !V_FLAG()) || (!N_FLAG() && V_FLAG()) || Z_FLAG());
}
RC_INLINE void r_j_GT_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0((N_FLAG() && V_FLAG() && !Z_FLAG()) || (!N_FLAG() && !V_FLAG() && !Z_FLAG()));
}
RC_INLINE void r_j_GT_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8((N_FLAG() && V_FLAG() && !Z_FLAG()) || (!N_FLAG() && !V_FLAG() && !Z_FLAG()));
}
RC_INLINE void r_j_GT_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x((N_FLAG() && V_FLAG() && !Z_FLAG()) || (!N_FLAG() && !V_FLAG() && !Z_FLAG()));
}
RC_INLINE void r_j_C_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(C_FLAG());
}
RC_INLINE void r_j_C_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(C_FLAG());
}
RC_INLINE void r_j_C_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(C_FLAG());
}
RC_INLINE void r_j_NC_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!C_FLAG());
}
RC_INLINE void r_j_NC_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!C_FLAG());
}
RC_INLINE void r_j_NC_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!C_FLAG());
}
RC_INLINE void r_j_EQ_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(Z_FLAG());
}
RC_INLINE void r_j_EQ_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(Z_FLAG());
}
RC_INLINE void r_j_EQ_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(Z_FLAG());
}
RC_INLINE void r_j_NE_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!Z_FLAG());
}
RC_INLINE void r_j_NE_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!Z_FLAG());
}
RC_INLINE void r_j_NE_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!Z_FLAG());
}
RC_INLINE void r_j_V_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(V_FLAG());
}
RC_INLINE void r_j_V_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(V_FLAG());
}
RC_INLINE void r_j_V_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(V_FLAG());
}
RC_INLINE void r_j_NV_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!V_FLAG());
}
RC_INLINE void r_j_NV_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!V_FLAG());
}
RC_INLINE void r_j_NV_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!V_FLAG());
}
RC_INLINE void r_j_N_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(N_FLAG());
}
RC_INLINE void r_j_N_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(N_FLAG());
}
RC_INLINE void r_j_N_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(N_FLAG());
}
RC_INLINE void r_j_NN_0(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_0(!N_FLAG());
}
RC_INLINE void r_j_NN_8(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_8(!N_FLAG());
}
RC_INLINE void r_j_NN_x(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	j_xx_x(!N_FLAG());
}

#define JUMP(R)                                                 \
{                                                               \
	m_pc = R##REG(DSTREG(op));                                       \
	CORRECT_ODD_PC("JUMP");                                     \
	COUNT_CYCLES(2);                                            \
}
RC_INLINE void r_jump_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; JUMP(A); }
RC_INLINE void r_jump_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; JUMP(B); }

RC_INLINE void r_popst(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	SET_ST(POP());
	COUNT_CYCLES(8);
}

RC_INLINE void r_pushst(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	PUSH(m_st);
	COUNT_CYCLES(2);
}

#define PUTST(R)                                                \
{                                                               \
	SET_ST(R##REG(DSTREG(op)));                                \
	COUNT_CYCLES(3);                                            \
}
RC_INLINE void r_putst_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PUTST(A); }
RC_INLINE void r_putst_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; PUTST(B); }

RC_INLINE void r_reti(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	int32_t st = POP();
	m_pc = POP();
	CORRECT_ODD_PC("RETI");
	SET_ST(st);
	COUNT_CYCLES(11);
}

RC_INLINE void r_rets(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	uint32_t offs;
	m_pc = POP();
	CORRECT_ODD_PC("RETS");
	offs = PARAM_N(op);
	if (offs)
	{
		SP()+=(offs<<4);
	}
	COUNT_CYCLES(7);
}

#define REV(R)                                                  \
{                                                               \
	R##REG(DSTREG(op)) = 0x0008;                                    \
	COUNT_CYCLES(1);                                            \
}
RC_INLINE void r_rev_a(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; REV(A); }
RC_INLINE void r_rev_b(const uint16_t op, const uint64_t P) { [[maybe_unused]] int k=0; REV(B); }

RC_INLINE void r_trap(const uint16_t op, const uint64_t P)
{ [[maybe_unused]] int k=0;
	uint32_t t = PARAM_N(op);
	if (t)
	{
		PUSH(m_pc);
		PUSH(m_st);
	}
	RESET_ST();
	m_pc = RLONG(0xffffffe0-(t<<5));
	CORRECT_ODD_PC("TRAP");
	COUNT_CYCLES(16);
}



	void r_pixblt_l_l(uint16_t op,uint64_t){ Tms34010::pixblt_l_l(op); }
	void r_pixblt_l_xy(uint16_t op,uint64_t){ Tms34010::pixblt_l_xy(op); }
	void r_pixblt_xy_l(uint16_t op,uint64_t){ Tms34010::pixblt_xy_l(op); }
	void r_pixblt_xy_xy(uint16_t op,uint64_t){ Tms34010::pixblt_xy_xy(op); }
	void r_pixblt_b_l(uint16_t op,uint64_t){ Tms34010::pixblt_b_l(op); }
	void r_pixblt_b_xy(uint16_t op,uint64_t){ Tms34010::pixblt_b_xy(op); }
	void r_fill_l(uint16_t op,uint64_t){ Tms34010::fill_l(op); }
	void r_fill_xy(uint16_t op,uint64_t){ Tms34010::fill_xy(op); }
	void r_line(uint16_t op,uint64_t){ Tms34010::line(op); }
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
