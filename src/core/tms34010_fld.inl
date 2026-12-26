// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
// Derived from the MAME TMS34010 core (Alex Pasadyn, Zsolt Vasvari, Aaron Giles).
// Modified: detached from the MAME framework, 34020 support removed.
// license:BSD-3-Clause
// copyright-holders:Alex Pasadyn,Zsolt Vasvari
/***************************************************************************

    TMS34010: Portable Texas Instruments TMS34010 emulator

    Copyright Alex Pasadyn/Zsolt Vasvari
    Parts based on code by Aaron Giles

***************************************************************************/



/***************************************************************************
    FIELD WRITE FUNCTIONS
***************************************************************************/

void Tms34010::wfield_01(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x01,16);
}

void Tms34010::wfield_02(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x03,15);
}

void Tms34010::wfield_03(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x07,14);
}

void Tms34010::wfield_04(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x0f,13);
}

void Tms34010::wfield_05(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x1f,12);
}

void Tms34010::wfield_06(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x3f,11);
}

void Tms34010::wfield_07(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x7f,10);
}

void Tms34010::wfield_08(offs_t offset, uint32_t data)
{
	WFIELDMAC_8();
}

void Tms34010::wfield_09(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x1ff,8);
}

void Tms34010::wfield_10(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x3ff,7);
}

void Tms34010::wfield_11(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x7ff,6);
}

void Tms34010::wfield_12(offs_t offset, uint32_t data)
{
	WFIELDMAC(0xfff,5);
}

void Tms34010::wfield_13(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x1fff,4);
}

void Tms34010::wfield_14(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x3fff,3);
}

void Tms34010::wfield_15(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x7fff,2);
}

void Tms34010::wfield_16(offs_t offset, uint32_t data)
{
	if (offset & 0x0f)
	{
		WFIELDMAC(0xffff,1);
	}
	else
	{
		TMS34010_WRMEM_WORD(offset,data);
	}
}

void Tms34010::wfield_17(offs_t offset, uint32_t data)
{
	WFIELDMAC(0x1ffff,0);
}

void Tms34010::wfield_18(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x3ffff,15);
}

void Tms34010::wfield_19(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x7ffff,14);
}

void Tms34010::wfield_20(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0xfffff,13);
}

void Tms34010::wfield_21(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x1fffff,12);
}

void Tms34010::wfield_22(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x3fffff,11);
}

void Tms34010::wfield_23(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x7fffff,10);
}

void Tms34010::wfield_24(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0xffffff,9);
}

void Tms34010::wfield_25(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x1ffffff,8);
}

void Tms34010::wfield_26(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x3ffffff,7);
}

void Tms34010::wfield_27(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x7ffffff,6);
}

void Tms34010::wfield_28(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0xfffffff,5);
}

void Tms34010::wfield_29(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x1fffffff,4);
}

void Tms34010::wfield_30(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x3fffffff,3);
}

void Tms34010::wfield_31(offs_t offset, uint32_t data)
{
	WFIELDMAC_BIG(0x7fffffff,2);
}

void Tms34010::wfield_32(offs_t offset, uint32_t data)
{
	WFIELDMAC_32();
}


const Tms34010::wfield_func Tms34010::s_wfield_functions[32] =
{
	&Tms34010::wfield_32, &Tms34010::wfield_01, &Tms34010::wfield_02, &Tms34010::wfield_03, &Tms34010::wfield_04, &Tms34010::wfield_05,
	&Tms34010::wfield_06, &Tms34010::wfield_07, &Tms34010::wfield_08, &Tms34010::wfield_09, &Tms34010::wfield_10, &Tms34010::wfield_11,
	&Tms34010::wfield_12, &Tms34010::wfield_13, &Tms34010::wfield_14, &Tms34010::wfield_15, &Tms34010::wfield_16, &Tms34010::wfield_17,
	&Tms34010::wfield_18, &Tms34010::wfield_19, &Tms34010::wfield_20, &Tms34010::wfield_21, &Tms34010::wfield_22, &Tms34010::wfield_23,
	&Tms34010::wfield_24, &Tms34010::wfield_25, &Tms34010::wfield_26, &Tms34010::wfield_27, &Tms34010::wfield_28, &Tms34010::wfield_29,
	&Tms34010::wfield_30, &Tms34010::wfield_31
};



/***************************************************************************
    FIELD READ FUNCTIONS (ZERO-EXTEND)
***************************************************************************/

uint32_t Tms34010::rfield_z_01(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x01,16);
	return ret;
}

uint32_t Tms34010::rfield_z_02(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x03,15);
	return ret;
}

uint32_t Tms34010::rfield_z_03(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x07,14);
	return ret;
}

uint32_t Tms34010::rfield_z_04(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x0f,13);
	return ret;
}

uint32_t Tms34010::rfield_z_05(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1f,12);
	return ret;
}

uint32_t Tms34010::rfield_z_06(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3f,11);
	return ret;
}

uint32_t Tms34010::rfield_z_07(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7f,10);
	return ret;
}

uint32_t Tms34010::rfield_z_08(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_8();
	return ret;
}

uint32_t Tms34010::rfield_z_09(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1ff,8);
	return ret;
}

uint32_t Tms34010::rfield_z_10(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3ff,7);
	return ret;
}

uint32_t Tms34010::rfield_z_11(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7ff,6);
	return ret;
}

uint32_t Tms34010::rfield_z_12(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0xfff,5);
	return ret;
}

uint32_t Tms34010::rfield_z_13(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1fff,4);
	return ret;
}

uint32_t Tms34010::rfield_z_14(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3fff,3);
	return ret;
}

uint32_t Tms34010::rfield_z_15(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7fff,2);
	return ret;
}

uint32_t Tms34010::rfield_z_16(offs_t offset)
{
	uint32_t ret;
	if (offset & 0x0f)
	{
		RFIELDMAC(0xffff,1);
	}

	else
		ret = TMS34010_RDMEM_WORD(offset);
	return ret;
}

uint32_t Tms34010::rfield_z_17(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1ffff,0);
	return ret;
}

uint32_t Tms34010::rfield_z_18(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3ffff,15);
	return ret;
}

uint32_t Tms34010::rfield_z_19(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7ffff,14);
	return ret;
}

uint32_t Tms34010::rfield_z_20(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xfffff,13);
	return ret;
}

uint32_t Tms34010::rfield_z_21(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1fffff,12);
	return ret;
}

uint32_t Tms34010::rfield_z_22(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3fffff,11);
	return ret;
}

uint32_t Tms34010::rfield_z_23(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7fffff,10);
	return ret;
}

uint32_t Tms34010::rfield_z_24(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xffffff,9);
	return ret;
}

uint32_t Tms34010::rfield_z_25(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1ffffff,8);
	return ret;
}

uint32_t Tms34010::rfield_z_26(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3ffffff,7);
	return ret;
}

uint32_t Tms34010::rfield_z_27(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7ffffff,6);
	return ret;
}

uint32_t Tms34010::rfield_z_28(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xfffffff,5);
	return ret;
}

uint32_t Tms34010::rfield_z_29(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1fffffff,4);
	return ret;
}

uint32_t Tms34010::rfield_z_30(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3fffffff,3);
	return ret;
}

uint32_t Tms34010::rfield_z_31(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7fffffff,2);
	return ret;
}

uint32_t Tms34010::rfield_32(offs_t offset)
{
	RFIELDMAC_32();
}


/***************************************************************************
    FIELD READ FUNCTIONS (SIGN-EXTEND)
***************************************************************************/

uint32_t Tms34010::rfield_s_01(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x01,16);
	return util::sext(ret, 1);
}

uint32_t Tms34010::rfield_s_02(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x03,15);
	return util::sext(ret, 2);
}

uint32_t Tms34010::rfield_s_03(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x07,14);
	return util::sext(ret, 3);
}

uint32_t Tms34010::rfield_s_04(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x0f,13);
	return util::sext(ret, 4);
}

uint32_t Tms34010::rfield_s_05(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1f,12);
	return util::sext(ret, 5);
}

uint32_t Tms34010::rfield_s_06(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3f,11);
	return util::sext(ret, 6);
}

uint32_t Tms34010::rfield_s_07(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7f,10);
	return util::sext(ret, 7);
}

uint32_t Tms34010::rfield_s_08(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_8();
	return (int32_t)(int8_t)ret;
}

uint32_t Tms34010::rfield_s_09(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1ff,8);
	return util::sext(ret, 9);
}

uint32_t Tms34010::rfield_s_10(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3ff,7);
	return util::sext(ret, 10);
}

uint32_t Tms34010::rfield_s_11(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7ff,6);
	return util::sext(ret, 11);
}

uint32_t Tms34010::rfield_s_12(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0xfff,5);
	return util::sext(ret, 12);
}

uint32_t Tms34010::rfield_s_13(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1fff,4);
	return util::sext(ret, 13);
}

uint32_t Tms34010::rfield_s_14(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x3fff,3);
	return util::sext(ret, 14);
}

uint32_t Tms34010::rfield_s_15(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x7fff,2);
	return util::sext(ret, 15);
}

uint32_t Tms34010::rfield_s_16(offs_t offset)
{
	uint32_t ret;
	if (offset & 0x0f)
	{
		RFIELDMAC(0xffff,1);
	}

	else
	{
		ret = TMS34010_RDMEM_WORD(offset);
	}

	return (int32_t)(int16_t)ret;
}

uint32_t Tms34010::rfield_s_17(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC(0x1ffff,0);
	return util::sext(ret, 17);
}

uint32_t Tms34010::rfield_s_18(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3ffff,15);
	return util::sext(ret, 18);
}

uint32_t Tms34010::rfield_s_19(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7ffff,14);
	return util::sext(ret, 19);
}

uint32_t Tms34010::rfield_s_20(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xfffff,13);
	return util::sext(ret, 20);
}

uint32_t Tms34010::rfield_s_21(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1fffff,12);
	return util::sext(ret, 21);
}

uint32_t Tms34010::rfield_s_22(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3fffff,11);
	return util::sext(ret, 22);
}

uint32_t Tms34010::rfield_s_23(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7fffff,10);
	return util::sext(ret, 23);
}

uint32_t Tms34010::rfield_s_24(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xffffff,9);
	return util::sext(ret, 24);
}

uint32_t Tms34010::rfield_s_25(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1ffffff,8);
	return util::sext(ret, 25);
}

uint32_t Tms34010::rfield_s_26(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3ffffff,7);
	return util::sext(ret, 26);
}

uint32_t Tms34010::rfield_s_27(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7ffffff,6);
	return util::sext(ret, 27);
}

uint32_t Tms34010::rfield_s_28(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0xfffffff,5);
	return util::sext(ret, 28);
}

uint32_t Tms34010::rfield_s_29(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x1fffffff,4);
	return util::sext(ret, 29);
}

uint32_t Tms34010::rfield_s_30(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x3fffffff,3);
	return util::sext(ret, 30);
}

uint32_t Tms34010::rfield_s_31(offs_t offset)
{
	uint32_t ret;
	RFIELDMAC_BIG(0x7fffffff,2);
	return util::sext(ret, 31);
}

const Tms34010::rfield_func Tms34010::s_rfield_functions[64] =
{
	&Tms34010::rfield_32  , &Tms34010::rfield_z_01, &Tms34010::rfield_z_02, &Tms34010::rfield_z_03, &Tms34010::rfield_z_04, &Tms34010::rfield_z_05,
	&Tms34010::rfield_z_06, &Tms34010::rfield_z_07, &Tms34010::rfield_z_08, &Tms34010::rfield_z_09, &Tms34010::rfield_z_10, &Tms34010::rfield_z_11,
	&Tms34010::rfield_z_12, &Tms34010::rfield_z_13, &Tms34010::rfield_z_14, &Tms34010::rfield_z_15, &Tms34010::rfield_z_16, &Tms34010::rfield_z_17,
	&Tms34010::rfield_z_18, &Tms34010::rfield_z_19, &Tms34010::rfield_z_20, &Tms34010::rfield_z_21, &Tms34010::rfield_z_22, &Tms34010::rfield_z_23,
	&Tms34010::rfield_z_24, &Tms34010::rfield_z_25, &Tms34010::rfield_z_26, &Tms34010::rfield_z_27, &Tms34010::rfield_z_28, &Tms34010::rfield_z_29,
	&Tms34010::rfield_z_30, &Tms34010::rfield_z_31,
	&Tms34010::rfield_32  , &Tms34010::rfield_s_01, &Tms34010::rfield_s_02, &Tms34010::rfield_s_03, &Tms34010::rfield_s_04, &Tms34010::rfield_s_05,
	&Tms34010::rfield_s_06, &Tms34010::rfield_s_07, &Tms34010::rfield_s_08, &Tms34010::rfield_s_09, &Tms34010::rfield_s_10, &Tms34010::rfield_s_11,
	&Tms34010::rfield_s_12, &Tms34010::rfield_s_13, &Tms34010::rfield_s_14, &Tms34010::rfield_s_15, &Tms34010::rfield_s_16, &Tms34010::rfield_s_17,
	&Tms34010::rfield_s_18, &Tms34010::rfield_s_19, &Tms34010::rfield_s_20, &Tms34010::rfield_s_21, &Tms34010::rfield_s_22, &Tms34010::rfield_s_23,
	&Tms34010::rfield_s_24, &Tms34010::rfield_s_25, &Tms34010::rfield_s_26, &Tms34010::rfield_s_27, &Tms34010::rfield_s_28, &Tms34010::rfield_s_29,
	&Tms34010::rfield_s_30, &Tms34010::rfield_s_31
};
