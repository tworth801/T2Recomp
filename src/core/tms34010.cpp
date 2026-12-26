// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
// Derived from the MAME TMS34010 core (Alex Pasadyn, Zsolt Vasvari, Aaron Giles).
// Modified: detached from the MAME framework, 34020 support removed.
#include "tms34010.hpp"
#include <bit>
#define logerror(...) ((void)0)
#define LOG(...) ((void)0)
namespace util { static inline int32_t sext(uint32_t v,unsigned w){return int32_t(v<<(32-w))>>(32-w);} }
static inline int64_t mul_32x32(int32_t a,int32_t b){return int64_t(a)*b;}
static inline uint64_t mulu_32x32(uint32_t a,uint32_t b){return uint64_t(a)*b;}
static inline uint8_t count_leading_zeros_32(uint32_t v){return uint8_t(std::countl_zero(v));}
static inline uint8_t count_leading_ones_32(uint32_t v){return uint8_t(std::countl_one(v));}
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

/* Break up Status Register into indiviual flags */
void Tms34010::SET_ST(uint32_t st)
{
	m_st = st;
	/* interrupts might have been enabled, check it */
	check_interrupt();
}

/* Intialize Status to 0x0010 */
void Tms34010::RESET_ST()
{
	SET_ST(0x00000010);
}

/* read memory byte */
uint32_t Tms34010::RBYTE(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_8();
	return ret;
}

/* write memory byte */
void Tms34010::WBYTE(offs_t offset, uint32_t data)
{
	WFIELDMAC_8();
}

/* read memory long */
uint32_t Tms34010::RLONG(offs_t offset)
{
	RFIELDMAC_32();
}

/* write memory long */
void Tms34010::WLONG(offs_t offset, uint32_t data)
{
	WFIELDMAC_32();
}

/* pushes/pops a value from the stack */
void Tms34010::PUSH(uint32_t data)
{
	SP() -= 0x20;
	WLONG(SP(), data);
}

int32_t Tms34010::POP()
{
	int32_t ret = RLONG(SP());
	SP() += 0x20;
	return ret;
}



/***************************************************************************
    PLANE MASKING
***************************************************************************/

// TMS34010 User's Guide, section 7 (Plane Masking). Protected planes
// read as zero before raster operations and retain their original bits
// on write. Register sources and non-pixel memory accesses are unaffected.
uint16_t Tms34010::plane_mask() const
{
	return m_is_34020 ? 0 : IOREG(REG_PMASK);
}

uint16_t Tms34010::pixel_read_word(offs_t address)
{
	return TMS34010_RDMEM_WORD(address) & ~plane_mask();
}

void Tms34010::pixel_write_word(offs_t address, uint16_t data)
{
	uint16_t const mask = plane_mask();
	if (mask)
		data = (data & ~mask) | (TMS34010_RDMEM_WORD(address) & mask);
	TMS34010_WRMEM_WORD(address, data);
}

// Reuse the destination word already fetched for a partial write or raster operation.
void Tms34010::pixel_write_word(offs_t address, uint16_t data, uint16_t original)
{
	uint16_t const mask = plane_mask();
	TMS34010_WRMEM_WORD(address, (data & ~mask) | (original & mask));
}


/***************************************************************************
    PIXEL READS
***************************************************************************/

#define RP(m1,m2)                                           \
	return (pixel_read_word(offset & 0xfffffff0) >> (offset & m1)) & m2;

uint32_t Tms34010::read_pixel_1(offs_t offset) { RP(0x0f,0x01) }
uint32_t Tms34010::read_pixel_2(offs_t offset) { RP(0x0e,0x03) }
uint32_t Tms34010::read_pixel_4(offs_t offset) { RP(0x0c,0x0f) }
uint32_t Tms34010::read_pixel_8(offs_t offset) { RP(0x08,0xff) }
uint32_t Tms34010::read_pixel_16(offs_t offset)
{
	return pixel_read_word(offset & 0xfffffff0);
}
uint32_t Tms34010::read_pixel_32(offs_t offset)
{
	/* TODO: Plane masking */
	return TMS34010_RDMEM_DWORD(offset & 0xffffffe0);
}

/* Shift register read */
uint32_t Tms34010::read_pixel_shiftreg(offs_t offset)
{
			m_to_shiftreg_cb(offset, &m_shiftreg[0]);
	return m_shiftreg[0];
}



/***************************************************************************
    PIXEL WRITES
***************************************************************************/

/* No Raster Op + No Transparency */
#define WP(m1,m2)                                                                           \
	uint32_t a = offset & 0xfffffff0;                                                       \
	uint32_t const original = TMS34010_RDMEM_WORD(a);                                       \
	uint32_t pix = original;                                                                \
	uint32_t shiftcount = offset & m1;                                                      \
																							\
	data &= m2;                                                                             \
	pix = (pix & ~(m2 << shiftcount)) | (data << shiftcount);                               \
	pixel_write_word(a, pix, original);

/* No Raster Op + Transparency */
#define WP_T(m1,m2)                                                                         \
	data &= m2;                                                                             \
	if (data)                                                                               \
	{                                                                                       \
		uint32_t a = offset & 0xfffffff0;                                                   \
		uint32_t const original = TMS34010_RDMEM_WORD(a);                                   \
		uint32_t pix = original;                                                            \
		uint32_t shiftcount = offset & m1;                                                  \
																							\
		pix = (pix & ~(m2 << shiftcount)) | (data << shiftcount);                           \
		pixel_write_word(a, pix, original);                                                 \
	}

/* Raster Op + No Transparency */
#define WP_R(m1,m2)                                                                         \
	uint32_t a = offset & 0xfffffff0;                                                       \
	uint32_t const original = TMS34010_RDMEM_WORD(a);                                       \
	uint32_t pix = original & ~plane_mask();                                                \
	uint32_t shiftcount = offset & m1;                                                      \
																							\
	data = (this->*m_raster_op)(data & m2, (pix >> shiftcount) & m2) & m2;                  \
	pix = (pix & ~(m2 << shiftcount)) | (data << shiftcount);                               \
	pixel_write_word(a, pix, original);

/* Raster Op + Transparency */
#define WP_R_T(m1,m2)                                                                       \
	uint32_t a = offset & 0xfffffff0;                                                       \
	uint32_t const original = TMS34010_RDMEM_WORD(a);                                       \
	uint32_t pix = original & ~plane_mask();                                                \
	uint32_t shiftcount = offset & m1;                                                      \
																							\
	data = (this->*m_raster_op)(data & m2, (pix >> shiftcount) & m2) & m2;                  \
	if (data)                                                                               \
	{                                                                                       \
		pix = (pix & ~(m2 << shiftcount)) | (data << shiftcount);                           \
		pixel_write_word(a, pix, original);                                                 \
	}

/* No Raster Op + No Transparency */
void Tms34010::write_pixel_1(offs_t offset, uint32_t data) { WP(0x0f, 0x01); }
void Tms34010::write_pixel_2(offs_t offset, uint32_t data) { WP(0x0e, 0x03); }
void Tms34010::write_pixel_4(offs_t offset, uint32_t data) { WP(0x0c, 0x0f); }
void Tms34010::write_pixel_8(offs_t offset, uint32_t data) { WP(0x08, 0xff); }
void Tms34010::write_pixel_16(offs_t offset, uint32_t data)
{
	pixel_write_word(offset & 0xfffffff0, data);
}
void Tms34010::write_pixel_32(offs_t offset, uint32_t data)
{
	/* TODO: plane masking */
	TMS34010_WRMEM_DWORD(offset & 0xffffffe0, data);
}

/* No Raster Op + Transparency */
void Tms34010::write_pixel_t_1(offs_t offset, uint32_t data) { WP_T(0x0f, 0x01); }
void Tms34010::write_pixel_t_2(offs_t offset, uint32_t data) { WP_T(0x0e, 0x03); }
void Tms34010::write_pixel_t_4(offs_t offset, uint32_t data) { WP_T(0x0c, 0x0f); }
void Tms34010::write_pixel_t_8(offs_t offset, uint32_t data) { WP_T(0x08, 0xff); }
void Tms34010::write_pixel_t_16(offs_t offset, uint32_t data)
{
	if (data)
		pixel_write_word(offset & 0xfffffff0, data);
}
void Tms34010::write_pixel_t_32(offs_t offset, uint32_t data)
{
	/* TODO: plane masking */
	if (data)
		TMS34010_WRMEM_DWORD(offset & 0xffffffe0, data);
}

/* Raster Op + No Transparency */
void Tms34010::write_pixel_r_1(offs_t offset, uint32_t data) { WP_R(0x0f, 0x01); }
void Tms34010::write_pixel_r_2(offs_t offset, uint32_t data) { WP_R(0x0e, 0x03); }
void Tms34010::write_pixel_r_4(offs_t offset, uint32_t data) { WP_R(0x0c, 0x0f); }
void Tms34010::write_pixel_r_8(offs_t offset, uint32_t data) { WP_R(0x08, 0xff); }
void Tms34010::write_pixel_r_16(offs_t offset, uint32_t data)
{
	uint32_t a = offset & 0xfffffff0;
	uint32_t const original = TMS34010_RDMEM_WORD(a);
	data = (this->*m_raster_op)(data, original & ~plane_mask());
	pixel_write_word(a, data, original);
}
void Tms34010::write_pixel_r_32(offs_t offset, uint32_t data)
{
	/* TODO: plane masking */
	uint32_t a = offset & 0xffffffe0;
	TMS34010_WRMEM_DWORD(a, (this->*m_raster_op)(data, TMS34010_RDMEM_DWORD(a)));
}

/* Raster Op + Transparency */
void Tms34010::write_pixel_r_t_1(offs_t offset, uint32_t data) { WP_R_T(0x0f,0x01); }
void Tms34010::write_pixel_r_t_2(offs_t offset, uint32_t data) { WP_R_T(0x0e,0x03); }
void Tms34010::write_pixel_r_t_4(offs_t offset, uint32_t data) { WP_R_T(0x0c,0x0f); }
void Tms34010::write_pixel_r_t_8(offs_t offset, uint32_t data) { WP_R_T(0x08,0xff); }
void Tms34010::write_pixel_r_t_16(offs_t offset, uint32_t data)
{
	uint32_t a = offset & 0xfffffff0;
	uint32_t const original = TMS34010_RDMEM_WORD(a);
	data = (this->*m_raster_op)(data, original & ~plane_mask());

	if (data)
		pixel_write_word(a, data, original);
}
void Tms34010::write_pixel_r_t_32(offs_t offset, uint32_t data)
{
	/* TODO: plane masking */
	uint32_t a = offset & 0xffffffe0;
	data = (this->*m_raster_op)(data, TMS34010_RDMEM_DWORD(a));

	if (data)
		TMS34010_WRMEM_DWORD(a, data);
}

/* Shift register write */
void Tms34010::write_pixel_shiftreg(offs_t offset, uint32_t data)
{
			m_from_shiftreg_cb(offset, &m_shiftreg[0]);
}



/***************************************************************************
    RASTER OPS
***************************************************************************/

/* Raster operations */
uint32_t Tms34010::raster_op_1(uint32_t newpix, uint32_t oldpix)  { return newpix & oldpix; }
uint32_t Tms34010::raster_op_2(uint32_t newpix, uint32_t oldpix)  { return newpix & ~oldpix; }
uint32_t Tms34010::raster_op_3(uint32_t newpix, uint32_t oldpix)  { return 0; }
uint32_t Tms34010::raster_op_4(uint32_t newpix, uint32_t oldpix)  { return newpix | ~oldpix; }
uint32_t Tms34010::raster_op_5(uint32_t newpix, uint32_t oldpix)  { return ~(newpix ^ oldpix); }
uint32_t Tms34010::raster_op_6(uint32_t newpix, uint32_t oldpix)  { return ~oldpix; }
uint32_t Tms34010::raster_op_7(uint32_t newpix, uint32_t oldpix)  { return ~(newpix | oldpix); }
uint32_t Tms34010::raster_op_8(uint32_t newpix, uint32_t oldpix)  { return newpix | oldpix; }
uint32_t Tms34010::raster_op_9(uint32_t newpix, uint32_t oldpix)  { return oldpix; }
uint32_t Tms34010::raster_op_10(uint32_t newpix, uint32_t oldpix) { return newpix ^ oldpix; }
uint32_t Tms34010::raster_op_11(uint32_t newpix, uint32_t oldpix) { return ~newpix & oldpix; }
uint32_t Tms34010::raster_op_12(uint32_t newpix, uint32_t oldpix) { return 0xffff; }
uint32_t Tms34010::raster_op_13(uint32_t newpix, uint32_t oldpix) { return ~newpix | oldpix; }
uint32_t Tms34010::raster_op_14(uint32_t newpix, uint32_t oldpix) { return ~(newpix & oldpix); }
uint32_t Tms34010::raster_op_15(uint32_t newpix, uint32_t oldpix) { return ~newpix; }
uint32_t Tms34010::raster_op_16(uint32_t newpix, uint32_t oldpix) { return newpix + oldpix; }
uint32_t Tms34010::raster_op_17(uint32_t newpix, uint32_t oldpix)
{
	uint32_t max = (uint32_t)0xffffffff >> (32 - IOREG(REG_PSIZE));
	uint32_t res = newpix + oldpix;
	return (res > max) ? max : res;
}
uint32_t Tms34010::raster_op_18(uint32_t newpix, uint32_t oldpix) { return oldpix - newpix; }
uint32_t Tms34010::raster_op_19(uint32_t newpix, uint32_t oldpix) { return (oldpix > newpix) ? oldpix - newpix : 0; }
uint32_t Tms34010::raster_op_20(uint32_t newpix, uint32_t oldpix) { return (oldpix > newpix) ? oldpix : newpix; }
uint32_t Tms34010::raster_op_21(uint32_t newpix, uint32_t oldpix) { return (oldpix > newpix) ? newpix : oldpix; }



/***************************************************************************
    OPCODE TABLE & IMPLEMENTATIONS
***************************************************************************/


#include "tms34010_fld.inl"
#include "tms34010_tbl.inl"
#include "tms34010_ops.inl"
#include "tms34010_gfx.inl"
/* Generate pending interrupts. */
void Tms34010::check_interrupt()
{
	int vector = 0;
	int irqline = -1;
	int irq;

	/* if we're not actively executing, skip it */
	if (!m_executing)
		return;

	/* check for NMI first */
	if (IOREG(REG_HSTCTLH) & 0x0100)
	{
		LOG("TMS34010 takes NMI\n");

		/* ack the NMI */
		IOREG(REG_HSTCTLH) &= ~0x0100;

		/* handle NMI mode bit */
		if (!(IOREG(REG_HSTCTLH) & 0x0200))
		{
			PUSH(m_pc);
			PUSH(m_st);
		}

		/* leap to the vector */
		RESET_ST();
		m_pc = RLONG(0xfffffee0);
		COUNT_CYCLES(16);
		return;
	}

	/* early out if everything else is disabled */
	irq = IOREG(REG_INTPEND) & IOREG(REG_INTENB);
	if (!IE_FLAG() || !irq)
		return;

	/* host interrupt */
	if (irq & TMS34010_HI)
	{
		LOG("TMS34010 takes HI\n");
		vector = 0xfffffec0;
	}

	/* display interrupt */
	else if (irq & TMS34010_DI)
	{
		LOG("TMS34010 takes DI\n");
		vector = 0xfffffea0;
	}

	/* window violation interrupt */
	else if (irq & TMS34010_WV)
	{
		LOG("TMS34010 takes WV\n");
		vector = 0xfffffe80;
	}

	/* external 1 interrupt */
	else if (irq & TMS34010_INT1)
	{
		LOG("TMS34010 takes INT1\n");
		vector = 0xffffffc0;
		irqline = 0;
	}

	/* external 2 interrupt */
	else if (irq & TMS34010_INT2)
	{
		LOG("TMS34010 takes INT2\n");
		vector = 0xffffffa0;
		irqline = 1;
	}

	/* if we took something, generate it */
	if (vector)
	{

		PUSH(m_pc);
		PUSH(m_st);
		RESET_ST();
		m_pc = RLONG(vector);
		COUNT_CYCLES(16);
	}
}



const Tms34010::pixel_write_func Tms34010::s_pixel_write_ops[4][6] =
{
	{ &Tms34010::write_pixel_1,     &Tms34010::write_pixel_2,     &Tms34010::write_pixel_4,     &Tms34010::write_pixel_8,     &Tms34010::write_pixel_16,     &Tms34010::write_pixel_32     },
	{ &Tms34010::write_pixel_r_1,   &Tms34010::write_pixel_r_2,   &Tms34010::write_pixel_r_4,   &Tms34010::write_pixel_r_8,   &Tms34010::write_pixel_r_16,   &Tms34010::write_pixel_r_32   },
	{ &Tms34010::write_pixel_t_1,   &Tms34010::write_pixel_t_2,   &Tms34010::write_pixel_t_4,   &Tms34010::write_pixel_t_8,   &Tms34010::write_pixel_t_16,   &Tms34010::write_pixel_t_32   },
	{ &Tms34010::write_pixel_r_t_1, &Tms34010::write_pixel_r_t_2, &Tms34010::write_pixel_r_t_4, &Tms34010::write_pixel_r_t_8, &Tms34010::write_pixel_r_t_16, &Tms34010::write_pixel_r_t_32 }
};

const Tms34010::pixel_read_func Tms34010::s_pixel_read_ops[6] =
{
	&Tms34010::read_pixel_1,        &Tms34010::read_pixel_2,      &Tms34010::read_pixel_4,      &Tms34010::read_pixel_8,      &Tms34010::read_pixel_16,      &Tms34010::read_pixel_32
};


void Tms34010::set_pixel_function()
{
	uint32_t i1,i2;

	if (IOREG(REG_DPYCTL) & 0x0800)
	{
		/* Shift Register Transfer */
		m_pixel_write = &Tms34010::write_pixel_shiftreg;
		m_pixel_read  = &Tms34010::read_pixel_shiftreg;
		return;
	}

	switch (IOREG(REG_PSIZE))
	{
		default:
		case 0x01: i2 = 0; break;
		case 0x02: i2 = 1; break;
		case 0x04: i2 = 2; break;
		case 0x08: i2 = 3; break;
		case 0x10: i2 = 4; break;
		case 0x20: i2 = 5; break;
	}

	if (IOREG(REG_CONTROL) & 0x20)
		i1 = m_raster_op ? 3 : 2;
	else
		i1 = m_raster_op ? 1 : 0;

	m_pixel_write = s_pixel_write_ops[i1][i2];
	m_pixel_read  = s_pixel_read_ops [i2];
}



/***************************************************************************
    RASTER OPS
***************************************************************************/

const Tms34010::raster_op_func Tms34010::s_raster_ops[32] =
{
	nullptr,                        &Tms34010::raster_op_1,  &Tms34010::raster_op_2,  &Tms34010::raster_op_3,
	&Tms34010::raster_op_4,  &Tms34010::raster_op_5,  &Tms34010::raster_op_6,  &Tms34010::raster_op_7,
	&Tms34010::raster_op_8,  &Tms34010::raster_op_9,  &Tms34010::raster_op_10, &Tms34010::raster_op_11,
	&Tms34010::raster_op_12, &Tms34010::raster_op_13, &Tms34010::raster_op_14, &Tms34010::raster_op_15,
	&Tms34010::raster_op_16, &Tms34010::raster_op_17, &Tms34010::raster_op_18, &Tms34010::raster_op_19,
	&Tms34010::raster_op_20, &Tms34010::raster_op_21, nullptr,                        nullptr,
	nullptr,                        nullptr,                        nullptr,                        nullptr,
	nullptr,                        nullptr,                        nullptr,                        nullptr,
};


void Tms34010::set_raster_op()
{
	m_raster_op = s_raster_ops[(IOREG(REG_CONTROL) >> 10) & 0x1f];
}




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
