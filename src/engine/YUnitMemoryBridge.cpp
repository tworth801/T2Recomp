#include "YUnitMemoryBridge.hpp"
namespace t2 {
std::expected<size_t,MemError> YUnitMemoryBridge::Offset(map::BitAddr a,size_t n) const {
	if(a&7) return std::unexpected(MemError::Misaligned);
	if(a<map::RamBase || a>=map::RamEnd) return std::unexpected(MemError::OutOfRange);
	const size_t o=(a-map::RamBase)>>3; if(o+n>ram_.size()) return std::unexpected(MemError::OutOfRange);
	return o;
}
std::expected<map::BitAddr,MemError> YUnitMemoryBridge::Deref(map::BitAddr p,map::BitAddr lo,map::BitAddr hi) const {
	return Read<uint32_t>(p).and_then([&](uint32_t v)->std::expected<map::BitAddr,MemError>{
		if(!v) return std::unexpected(MemError::NullPointer);
		if(v<lo||v>=hi||(v&15)) return std::unexpected(MemError::OutOfRange);
		return v; });
}
void YUnitMemoryBridge::ApplyCheats(const CheatState& c) {
	const int stage=Stage();
	for(size_t i=0;i<2;i++) {
		const auto base=map::Player[i]; const auto& p=c.player[i];
		// Only a living player is topped up. Writing energy into a dead or absent player would leave
		// the game in a state it never expects (alive without having joined).
		if(Read<uint16_t>(base+map::player::Energy).value_or(0)==0) continue;
		// Refilling energy alone is not enough: several hits in one tick can exceed 100 points. Keeping the
		// game's own post-spawn shield running makes its damage routine reject every hit.
		if(p.energy) { (void)Write<uint16_t>(base+map::player::Energy,map::EnergyMax); (void)Write<uint16_t>(base+map::player::Shield,60); }
		if(p.gunPower) (void)Write<uint16_t>(base+map::player::GunPower,map::GunPowerMax);
		if(p.rockets && Read<uint16_t>(base+map::player::Rockets).value_or(0)<map::RocketsMax) (void)Write<uint16_t>(base+map::player::Rockets,map::RocketsMax);
	}
	if(c.protectVehicle && stage==3) {
		if(auto obj=Deref(map::VehiclePtr,map::ObjectPool,map::ObjectPoolEnd)) {
			const auto dmg=Read<uint8_t>(*obj+map::vehicle::Damage).value_or(0xff);
			if(dmg<6) { (void)Write<uint8_t>(*obj+map::vehicle::Damage,0); (void)Write<uint8_t>(*obj+map::vehicle::Hits,0); }
		}
	}
	if(c.credits99 && cmos_.size()>map::CmosCreditsCheck) { cmos_[map::CmosCredits]=99; cmos_[map::CmosCreditsCheck]=uint16_t(uint8_t(~99u)); }
}
} // namespace t2
