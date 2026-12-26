// T2MemoryMap.hpp - Terminator 2: Judgment Day (Midway 1991), program revision LA4 (08/03/92).
//
// All addresses are TMS34010 *bit* addresses. Every entry marked [verified] was found and then
// tested against the running LA4 program; nothing here was copied from a cheat list.
// Other revisions (LA1-LA3) move code and possibly data: use the RAM scanner in the F1 menu.
#pragma once
#include <cstdint>
#include <array>
#include <string_view>

namespace t2::map {
using BitAddr = uint32_t;

inline constexpr BitAddr RamBase = 0x01000000, RamEnd = 0x01100000;   // 128 KiB work RAM

// ---- player structures (static, one per player) ----------------------------------------------
inline constexpr std::array<BitAddr,2> Player{ 0x010A2300, 0x010A28B0 };          // [verified] stride 0x5B0
namespace player {                                                                 // 16-bit fields
	inline constexpr BitAddr GunX     = 0x0D0;   // [verified] 0..399, screen space
	inline constexpr BitAddr GunY     = 0x0E0;   // [verified] 0..255
	inline constexpr BitAddr Energy   = 0x100;   // [verified] 100 = full, 0 = dead (high word of a 16.16 value at 0x0F0)
	inline constexpr BitAddr GunPower = 0x110;   // [verified] 220 = cool, drops while firing
	inline constexpr BitAddr Rockets  = 0x120;   // [verified] 25 at game start
	inline constexpr BitAddr Shield   = 0x380;   // [verified] ticks of invulnerability left; tested by the damage routine at 0xFFC45E00
}
inline constexpr uint16_t EnergyMax=100, GunPowerMax=220, RocketsMax=25;

// ---- game flow --------------------------------------------------------------------------------
inline constexpr BitAddr Stage = 0x010A32F0;     // [verified] 1..7; +20 while a failed mission restarts
inline constexpr BitAddr StartStageRom = 0xFFC18740; // [verified] ROM word copied into Stage at game start
struct StageInfo { int id; const char *name,*nameNl; };
inline constexpr std::array<StageInfo,7> Stages{{ {1,"1 - Battlefield 2029","1 - Slagveld 2029"},{2,"2 - Human hideout","2 - Menselijke schuilplaats"},{3,"3 - John Connor's truck","3 - John Connors truck"},
	{4,"4 - Skynet","4 - Skynet"},{5,"5 - Cyberdyne","5 - Cyberdyne"},{6,"6 - SWAT van","6 - SWAT-busje"},{7,"7 - Steel mill / T-1000","7 - Staalfabriek / T-1000"} }};

// ---- vehicle (stage 3): dynamic object ----------------------------------------------------------
// VehiclePtr -> object; the object lives in a pool and moves every time the vehicle is created.
inline constexpr BitAddr VehiclePtr = 0x010E4BA0;   // [verified] 32-bit pointer
namespace vehicle {                                  // 8-bit fields inside the object
	inline constexpr BitAddr Hits   = 0x4A0;         // [verified] hits in the current damage step
	inline constexpr BitAddr Damage = 0x4A8;         // [verified] damage step, destroyed at 6
}
inline constexpr BitAddr ObjectPool=0x01008000, ObjectPoolEnd=0x01085000;
// Stage 6: the van has no counter. It dies when the police helicopter reaches it; the test is the
// jump at 0xFFCAD990, which Tms34010::code_hook() can skip. [verified]

// ---- credits: battery-backed CMOS, page 1, 8-bit value plus one's complement --------------------
inline constexpr uint32_t CmosCredits=0x11C2, CmosCreditsCheck=0x11C9;   // [verified] word index in CMOS

// ---- renderer: object clip window ----------------------------------------------------------------
inline constexpr BitAddr ClipX0=0x0100F690, ClipY0=0x0100F6A0, ClipX1=0x0100F6B0, ClipY1=0x0100F6C0; // [verified] 0,0,400,254
inline constexpr int PlayfieldW=400, PlayfieldH=254;

// ---- in-game crosshair sprite (graphics ROM byte offset, 28x25) -----------------------------------
inline constexpr uint32_t CrosshairGfx=0x403370; inline constexpr int CrosshairW=28, CrosshairH=25;     // [verified]
} // namespace t2::map
