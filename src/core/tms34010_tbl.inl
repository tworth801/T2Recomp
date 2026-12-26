// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
// Derived from the MAME TMS34010 core (Alex Pasadyn, Zsolt Vasvari, Aaron Giles).
// Modified: detached from the MAME framework, 34020 support removed.
// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
/*** TMS34010: Portable TMS34010 emulator ***********************************

    Copyright Alex Pasadyn/Zsolt Vasvari

    Opcode Table

*****************************************************************************/

// 34010 Opcode Table
const Tms34010::opcode_func Tms34010::s_opcode_table[65536 >> 4] =
{
	// 0x0000 0x0010 0x0020 0x0030 ... 0x00f0
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::rev_a,      &Tms34010::rev_b,      &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0x0100
	&Tms34010::emu,        &Tms34010::unimpl,     &Tms34010::exgpc_a,    &Tms34010::exgpc_b,    &Tms34010::getpc_a,    &Tms34010::getpc_b,    &Tms34010::jump_a,     &Tms34010::jump_b,
	&Tms34010::getst_a,    &Tms34010::getst_b,    &Tms34010::putst_a,    &Tms34010::putst_b,    &Tms34010::popst,      &Tms34010::unimpl,     &Tms34010::pushst,     &Tms34010::unimpl,
	// 0x0200
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0300
	&Tms34010::nop,        &Tms34010::unimpl,     &Tms34010::clrc,       &Tms34010::unimpl,     &Tms34010::movb_aa,    &Tms34010::unimpl,     &Tms34010::dint,       &Tms34010::unimpl,
	&Tms34010::abs_a,      &Tms34010::abs_b,      &Tms34010::neg_a,      &Tms34010::neg_b,      &Tms34010::negb_a,     &Tms34010::negb_b,     &Tms34010::not_a,      &Tms34010::not_b,
	// 0x0400
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0500
	&Tms34010::sext0_a,    &Tms34010::sext0_b,    &Tms34010::zext0_a,    &Tms34010::zext0_b,    &Tms34010::setf0,      &Tms34010::setf0,      &Tms34010::setf0,      &Tms34010::setf0,
	&Tms34010::move0_ra_a, &Tms34010::move0_ra_b, &Tms34010::move0_ar_a, &Tms34010::move0_ar_b, &Tms34010::move0_aa,   &Tms34010::unimpl,     &Tms34010::movb_ra_a,  &Tms34010::movb_ra_b,
	// 0x0600
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0x0700
	&Tms34010::sext1_a,    &Tms34010::sext1_b,    &Tms34010::zext1_a,    &Tms34010::zext1_b,    &Tms34010::setf1,      &Tms34010::setf1,      &Tms34010::setf1,      &Tms34010::setf1,
	&Tms34010::move1_ra_a, &Tms34010::move1_ra_b, &Tms34010::move1_ar_a, &Tms34010::move1_ar_b, &Tms34010::move1_aa,   &Tms34010::unimpl,     &Tms34010::movb_ar_a,  &Tms34010::movb_ar_b,
	// 0x0800
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0900
	&Tms34010::trap,       &Tms34010::trap,       &Tms34010::call_a,     &Tms34010::call_b,     &Tms34010::reti,       &Tms34010::unimpl,     &Tms34010::rets,       &Tms34010::rets,
	&Tms34010::mmtm_a,     &Tms34010::mmtm_b,     &Tms34010::mmfm_a,     &Tms34010::mmfm_b,     &Tms34010::movi_w_a,   &Tms34010::movi_w_b,   &Tms34010::movi_l_a,   &Tms34010::movi_l_b,
	// 0x0a00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0b00
	&Tms34010::addi_w_a,   &Tms34010::addi_w_b,   &Tms34010::addi_l_a,   &Tms34010::addi_l_b,   &Tms34010::cmpi_w_a,   &Tms34010::cmpi_w_b,   &Tms34010::cmpi_l_a,   &Tms34010::cmpi_l_b,
	&Tms34010::andi_a,     &Tms34010::andi_b,     &Tms34010::ori_a,      &Tms34010::ori_b,      &Tms34010::xori_a,     &Tms34010::xori_b,     &Tms34010::subi_w_a,   &Tms34010::subi_w_b,
	// 0x0c00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0d00
	&Tms34010::subi_l_a,   &Tms34010::subi_l_b,   &Tms34010::unimpl,     &Tms34010::callr,      &Tms34010::unimpl,     &Tms34010::calla,      &Tms34010::eint,       &Tms34010::unimpl,
	&Tms34010::dsj_a,      &Tms34010::dsj_b,      &Tms34010::dsjeq_a,    &Tms34010::dsjeq_b,    &Tms34010::dsjne_a,    &Tms34010::dsjne_b,    &Tms34010::setc,       &Tms34010::unimpl,
	// 0x0e00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x0f00
	&Tms34010::pixblt_l_l, &Tms34010::unimpl,     &Tms34010::pixblt_l_xy,&Tms34010::unimpl,     &Tms34010::pixblt_xy_l,&Tms34010::unimpl,     &Tms34010::pixblt_xy_xy,&Tms34010::unimpl,
	&Tms34010::pixblt_b_l, &Tms34010::unimpl,     &Tms34010::pixblt_b_xy,&Tms34010::unimpl,     &Tms34010::fill_l,     &Tms34010::unimpl,     &Tms34010::fill_xy,    &Tms34010::unimpl,
	// 0x1000
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	// 0x1100
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	// 0x1200
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	// 0x1300
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	&Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,     &Tms34010::addk_a,     &Tms34010::addk_b,
	// 0x1400
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	// 0x1500
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	// 0x1600
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	// 0x1700
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	&Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,     &Tms34010::subk_a,     &Tms34010::subk_b,
	// 0x1800
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	// 0x1900
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	// 0x1a00
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	// 0x1b00
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	&Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,     &Tms34010::movk_a,     &Tms34010::movk_b,
	// 0x1c00
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	// 0x1d00
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	// 0x1e00
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	// 0x1f00
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	&Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,   &Tms34010::btst_k_a,   &Tms34010::btst_k_b,
	// 0x2000
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	// 0x2100
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	// 0x2200
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	// 0x2300
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	&Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,    &Tms34010::sla_k_a,    &Tms34010::sla_k_b,
	// 0x2400
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	// 0x2500
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	// 0x2600
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	// 0x2700
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	&Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,    &Tms34010::sll_k_a,    &Tms34010::sll_k_b,
	// 0x2800
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	// 0x2900
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	// 0x2a00
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	// 0x2b00
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	&Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,    &Tms34010::sra_k_a,    &Tms34010::sra_k_b,
	// 0x2c00
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	// 0x2d00
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	// 0x2e00
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	// 0x2f00
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	&Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,    &Tms34010::srl_k_a,    &Tms34010::srl_k_b,
	// 0x3000
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	// 0x3100
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	// 0x3200
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	// 0x3300
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	&Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,     &Tms34010::rl_k_a,     &Tms34010::rl_k_b,
	// 0x3400
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x3500
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x3600
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x3700
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x3800
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3900
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3a00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3b00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3c00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3d00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3e00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x3f00
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	&Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,     &Tms34010::dsjs_a,     &Tms34010::dsjs_b,
	// 0x4000
	&Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,
	&Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,
	// 0x4100
	&Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,
	&Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,      &Tms34010::add_a,      &Tms34010::add_b,
	// 0x4200
	&Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,
	&Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,
	// 0x4300
	&Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,
	&Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,     &Tms34010::addc_a,     &Tms34010::addc_b,
	// 0x4400
	&Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,
	&Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,
	// 0x4500
	&Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,
	&Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,      &Tms34010::sub_a,      &Tms34010::sub_b,
	// 0x4600
	&Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,
	&Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,
	// 0x4700
	&Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,
	&Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,     &Tms34010::subb_a,     &Tms34010::subb_b,
	// 0x4800
	&Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,
	&Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,
	// 0x4900
	&Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,
	&Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,      &Tms34010::cmp_a,      &Tms34010::cmp_b,
	// 0x4a00
	&Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,
	&Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,
	// 0x4b00
	&Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,
	&Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,   &Tms34010::btst_r_a,   &Tms34010::btst_r_b,
	// 0x4c00
	&Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,
	&Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,
	// 0x4d00
	&Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,
	&Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,  &Tms34010::move_rr_a,  &Tms34010::move_rr_b,
	// 0x4e00
	&Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx,
	&Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx,
	// 0x4f00
	&Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx,
	&Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx, &Tms34010::move_rr_ax, &Tms34010::move_rr_bx,
	// 0x5000
	&Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,
	&Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,
	// 0x5100
	&Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,
	&Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,      &Tms34010::and_a,      &Tms34010::and_b,
	// 0x5200
	&Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,
	&Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,
	// 0x5300
	&Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,
	&Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,     &Tms34010::andn_a,     &Tms34010::andn_b,
	// 0x5400
	&Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,
	&Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,
	// 0x5500
	&Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,
	&Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,       &Tms34010::or_a,       &Tms34010::or_b,
	// 0x5600
	&Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,
	&Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,
	// 0x5700
	&Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,
	&Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,      &Tms34010::xor_a,      &Tms34010::xor_b,
	// 0x5800
	&Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,
	&Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,
	// 0x5900
	&Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,
	&Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,     &Tms34010::divs_a,     &Tms34010::divs_b,
	// 0x5a00
	&Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,
	&Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,
	// 0x5b00
	&Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,
	&Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,     &Tms34010::divu_a,     &Tms34010::divu_b,
	// 0x5c00
	&Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,
	&Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,
	// 0x5d00
	&Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,
	&Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,     &Tms34010::mpys_a,     &Tms34010::mpys_b,
	// 0x5e00
	&Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,
	&Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,
	// 0x5f00
	&Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,
	&Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,     &Tms34010::mpyu_a,     &Tms34010::mpyu_b,
	// 0x6000
	&Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,
	&Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,
	// 0x6100
	&Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,
	&Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,    &Tms34010::sla_r_a,    &Tms34010::sla_r_b,
	// 0x6200
	&Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,
	&Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,
	// 0x6300
	&Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,
	&Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,    &Tms34010::sll_r_a,    &Tms34010::sll_r_b,
	// 0x6400
	&Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,
	&Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,
	// 0x6500
	&Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,
	&Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,    &Tms34010::sra_r_a,    &Tms34010::sra_r_b,
	// 0x6600
	&Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,
	&Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,
	// 0x6700
	&Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,
	&Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,    &Tms34010::srl_r_a,    &Tms34010::srl_r_b,
	// 0x6800
	&Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,
	&Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,
	// 0x6900
	&Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,
	&Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,     &Tms34010::rl_r_a,     &Tms34010::rl_r_b,
	// 0x6a00
	&Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,
	&Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,
	// 0x6b00
	&Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,
	&Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,      &Tms34010::lmo_a,      &Tms34010::lmo_b,
	// 0x6c00
	&Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,
	&Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,
	// 0x6d00
	&Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,
	&Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,     &Tms34010::mods_a,     &Tms34010::mods_b,
	// 0x6e00
	&Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,
	&Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,
	// 0x6f00
	&Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,
	&Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,     &Tms34010::modu_a,     &Tms34010::modu_b,
	// 0x7000
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7100
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7200
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7300
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7400
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7500
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7600
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7700
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7800
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7900
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7a00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7b00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7c00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7d00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7e00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x7f00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x8000
	&Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b,
	&Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b,
	// 0x8100
	&Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b,
	&Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b, &Tms34010::move0_rn_a, &Tms34010::move0_rn_b,
	// 0x8200
	&Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b,
	&Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b,
	// 0x8300
	&Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b,
	&Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b, &Tms34010::move1_rn_a, &Tms34010::move1_rn_b,
	// 0x8400
	&Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b,
	&Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b,
	// 0x8500
	&Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b,
	&Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b, &Tms34010::move0_nr_a, &Tms34010::move0_nr_b,
	// 0x8600
	&Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b,
	&Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b,
	// 0x8700
	&Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b,
	&Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b, &Tms34010::move1_nr_a, &Tms34010::move1_nr_b,
	// 0x8800
	&Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b,
	&Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b,
	// 0x8900
	&Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b,
	&Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b, &Tms34010::move0_nn_a, &Tms34010::move0_nn_b,
	// 0x8a00
	&Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b,
	&Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b,
	// 0x8b00
	&Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b,
	&Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b, &Tms34010::move1_nn_a, &Tms34010::move1_nn_b,
	// 0x8c00
	&Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,
	&Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,
	// 0x8d00
	&Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,
	&Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,  &Tms34010::movb_rn_a,  &Tms34010::movb_rn_b,
	// 0x8e00
	&Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,
	&Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,
	// 0x8f00
	&Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,
	&Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,  &Tms34010::movb_nr_a,  &Tms34010::movb_nr_b,
	// 0x9000
	&Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,
	&Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,
	// 0x9100
	&Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,
	&Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,   &Tms34010::move0_r_ni_a,   &Tms34010::move0_r_ni_b,
	// 0x9200
	&Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,
	&Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,
	// 0x9300
	&Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,
	&Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,   &Tms34010::move1_r_ni_a,   &Tms34010::move1_r_ni_b,
	// 0x9400
	&Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,
	&Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,
	// 0x9500
	&Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,
	&Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,   &Tms34010::move0_ni_r_a,   &Tms34010::move0_ni_r_b,
	// 0x9600
	&Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,
	&Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,
	// 0x9700
	&Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,
	&Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,   &Tms34010::move1_ni_r_a,   &Tms34010::move1_ni_r_b,
	// 0x9800
	&Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,
	&Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,
	// 0x9900
	&Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,
	&Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,  &Tms34010::move0_ni_ni_a,  &Tms34010::move0_ni_ni_b,
	// 0x9a00
	&Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,
	&Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,
	// 0x9b00
	&Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,
	&Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,  &Tms34010::move1_ni_ni_a,  &Tms34010::move1_ni_ni_b,
	// 0x9c00
	&Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,
	&Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,
	// 0x9d00
	&Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,
	&Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,  &Tms34010::movb_nn_a,  &Tms34010::movb_nn_b,
	// 0x9e00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0x9f00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xa000
	&Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,
	&Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,
	// 0xa100
	&Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,
	&Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,   &Tms34010::move0_r_dn_a,   &Tms34010::move0_r_dn_b,
	// 0xa200
	&Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,
	&Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,
	// 0xa300
	&Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,
	&Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,   &Tms34010::move1_r_dn_a,   &Tms34010::move1_r_dn_b,
	// 0xa400
	&Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,
	&Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,
	// 0xa500
	&Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,
	&Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,   &Tms34010::move0_dn_r_a,   &Tms34010::move0_dn_r_b,
	// 0xa600
	&Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,
	&Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,
	// 0xa700
	&Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,
	&Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,   &Tms34010::move1_dn_r_a,   &Tms34010::move1_dn_r_b,
	// 0xa800
	&Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,
	&Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,
	// 0xa900
	&Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,
	&Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,  &Tms34010::move0_dn_dn_a,  &Tms34010::move0_dn_dn_b,
	// 0xaa00
	&Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,
	&Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,
	// 0xab00
	&Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,
	&Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,  &Tms34010::move1_dn_dn_a,  &Tms34010::move1_dn_dn_b,
	// 0xac00
	&Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,
	&Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,
	// 0xad00
	&Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,
	&Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,    &Tms34010::movb_r_no_a,    &Tms34010::movb_r_no_b,
	// 0xae00
	&Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,
	&Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,
	// 0xaf00
	&Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,
	&Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,    &Tms34010::movb_no_r_a,    &Tms34010::movb_no_r_b,
	// 0xb000
	&Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,
	&Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,
	// 0xb100
	&Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,
	&Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,   &Tms34010::move0_r_no_a,   &Tms34010::move0_r_no_b,
	// 0xb200
	&Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,
	&Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,
	// 0xb300
	&Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,
	&Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,   &Tms34010::move1_r_no_a,   &Tms34010::move1_r_no_b,
	// 0xb400
	&Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,
	&Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,
	// 0xb500
	&Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,
	&Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,   &Tms34010::move0_no_r_a,   &Tms34010::move0_no_r_b,
	// 0xb600
	&Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,
	&Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,
	// 0xb700
	&Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,
	&Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,   &Tms34010::move1_no_r_a,   &Tms34010::move1_no_r_b,
	// 0xb800
	&Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,
	&Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,
	// 0xb900
	&Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,
	&Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,  &Tms34010::move0_no_no_a,  &Tms34010::move0_no_no_b,
	// 0xba00
	&Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,
	&Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,
	// 0xbb00
	&Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,
	&Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,  &Tms34010::move1_no_no_a,  &Tms34010::move1_no_no_b,
	// 0xbc00
	&Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,
	&Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,
	// 0xbd00
	&Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,
	&Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,   &Tms34010::movb_no_no_a,   &Tms34010::movb_no_no_b,
	// 0xbe00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xbf00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xc000
	&Tms34010::j_UC_0,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,
	&Tms34010::j_UC_8,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,     &Tms34010::j_UC_x,
	// 0xc100
	&Tms34010::j_P_0,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,
	&Tms34010::j_P_8,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,      &Tms34010::j_P_x,
	// 0xc200
	&Tms34010::j_LS_0,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,
	&Tms34010::j_LS_8,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,     &Tms34010::j_LS_x,
	// 0xc300
	&Tms34010::j_HI_0,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,
	&Tms34010::j_HI_8,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,     &Tms34010::j_HI_x,
	// 0xc400
	&Tms34010::j_LT_0,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,
	&Tms34010::j_LT_8,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,     &Tms34010::j_LT_x,
	// 0xc500
	&Tms34010::j_GE_0,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,
	&Tms34010::j_GE_8,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,     &Tms34010::j_GE_x,
	// 0xc600
	&Tms34010::j_LE_0,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,
	&Tms34010::j_LE_8,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,     &Tms34010::j_LE_x,
	// 0xc700
	&Tms34010::j_GT_0,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,
	&Tms34010::j_GT_8,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,     &Tms34010::j_GT_x,
	// 0xc800
	&Tms34010::j_C_0,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,
	&Tms34010::j_C_8,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,      &Tms34010::j_C_x,
	// 0xc900
	&Tms34010::j_NC_0,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,
	&Tms34010::j_NC_8,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,     &Tms34010::j_NC_x,
	// 0xca00
	&Tms34010::j_EQ_0,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,
	&Tms34010::j_EQ_8,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,     &Tms34010::j_EQ_x,
	// 0xcb00
	&Tms34010::j_NE_0,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,
	&Tms34010::j_NE_8,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,     &Tms34010::j_NE_x,
	// 0xcc00
	&Tms34010::j_V_0,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,
	&Tms34010::j_V_8,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,      &Tms34010::j_V_x,
	// 0xcd00
	&Tms34010::j_NV_0,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,
	&Tms34010::j_NV_8,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,     &Tms34010::j_NV_x,
	// 0xce00
	&Tms34010::j_N_0,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,
	&Tms34010::j_N_8,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,      &Tms34010::j_N_x,
	// 0xcf00
	&Tms34010::j_NN_0,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,
	&Tms34010::j_NN_8,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,     &Tms34010::j_NN_x,
	// 0xd000
	&Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,
	&Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,
	// 0xd100
	&Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,
	&Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,  &Tms34010::move0_no_ni_a,  &Tms34010::move0_no_ni_b,
	// 0xd200
	&Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,
	&Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,
	// 0xd300
	&Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,
	&Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,  &Tms34010::move1_no_ni_a,  &Tms34010::move1_no_ni_b,
	// 0xd400
	&Tms34010::move0_a_ni_a,&Tms34010::move0_a_ni_b,&Tms34010::unimpl,   &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xd500
	&Tms34010::exgf0_a,    &Tms34010::exgf0_b,    &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xd600
	&Tms34010::move1_a_ni_a,&Tms34010::move1_a_ni_b,&Tms34010::unimpl,   &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xd700
	&Tms34010::exgf1_a,    &Tms34010::exgf1_b,    &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xd800
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xd900
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xda00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xdb00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xdc00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xdd00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xde00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xdf00
	&Tms34010::unimpl,     &Tms34010::line,       &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::line,       &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xe000
	&Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,
	&Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,
	// 0xe100
	&Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,
	&Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,   &Tms34010::add_xy_a,   &Tms34010::add_xy_b,
	// 0xe200
	&Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,
	&Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,
	// 0xe300
	&Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,
	&Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,   &Tms34010::sub_xy_a,   &Tms34010::sub_xy_b,
	// 0xe400
	&Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,
	&Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,
	// 0xe500
	&Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,
	&Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,   &Tms34010::cmp_xy_a,   &Tms34010::cmp_xy_b,
	// 0xe600
	&Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,
	&Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,
	// 0xe700
	&Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,
	&Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,      &Tms34010::cpw_a,      &Tms34010::cpw_b,
	// 0xe800
	&Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,
	&Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,
	// 0xe900
	&Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,
	&Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,    &Tms34010::cvxyl_a,    &Tms34010::cvxyl_b,
	// 0xea00
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xeb00
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	&Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,     &Tms34010::unimpl,
	// 0xec00
	&Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,
	&Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,
	// 0xed00
	&Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,
	&Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,     &Tms34010::movx_a,     &Tms34010::movx_b,
	// 0xee00
	&Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,
	&Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,
	// 0xef00
	&Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,
	&Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,     &Tms34010::movy_a,     &Tms34010::movy_b,
	// 0xf000
	&Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,
	&Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,
	// 0xf100
	&Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,
	&Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,    &Tms34010::pixt_rixy_a,    &Tms34010::pixt_rixy_b,
	// 0xf200
	&Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,
	&Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,
	// 0xf300
	&Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,
	&Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,    &Tms34010::pixt_ixyr_a,    &Tms34010::pixt_ixyr_b,
	// 0xf400
	&Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,
	&Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,
	// 0xf500
	&Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,
	&Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,  &Tms34010::pixt_ixyixy_a,  &Tms34010::pixt_ixyixy_b,
	// 0xf600
	&Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,
	&Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,
	// 0xf700
	&Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,
	&Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,     &Tms34010::drav_a,     &Tms34010::drav_b,
	// 0xf800
	&Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,
	&Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,
	// 0xf900
	&Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,
	&Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,  &Tms34010::pixt_ri_a,  &Tms34010::pixt_ri_b,
	// 0xfa00
	&Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,
	&Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,
	// 0xfb00
	&Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,
	&Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,  &Tms34010::pixt_ir_a,  &Tms34010::pixt_ir_b,
	// 0xfc00
	&Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,
	&Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,
	// 0xfd00
	&Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,
	&Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,  &Tms34010::pixt_ii_a,  &Tms34010::pixt_ii_b,
	// 0xfe00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	// 0xff00
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop,
	&Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,      &Tms34010::illop,    &Tms34010::illop
};
