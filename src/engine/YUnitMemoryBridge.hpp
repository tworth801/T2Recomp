// YUnitMemoryBridge.hpp - bounds-checked, endian-correct access to emulated Y-Unit memory.
#pragma once
#include "EngineConfig.hpp"
#include "T2MemoryMap.hpp"
#include <bit>
#include <concepts>
#include <cstring>
#include <expected>
#include <span>
#include <type_traits>

namespace t2 {
enum class MemError { OutOfRange, Misaligned, NullPointer };

template<class T> concept RamValue = std::is_trivially_copyable_v<T> && std::integral<T> && !std::same_as<T,bool> && (sizeof(T)<=4);

class YUnitMemoryBridge {
public:
	YUnitMemoryBridge(std::span<uint8_t> ram, std::span<uint16_t> cmos) : ram_(ram), cmos_(cmos) {}

	// addr is a TMS34010 bit address. The CPU itself accepts any bit offset; game variables are
	// always at least byte aligned, so a non-byte address is reported instead of silently masked.
	template<RamValue T> [[nodiscard]] std::expected<T,MemError> Read(map::BitAddr addr) const {
		auto o=Offset(addr,sizeof(T)); if(!o) return std::unexpected(o.error());
		std::array<uint8_t,sizeof(T)> b; std::memcpy(b.data(),ram_.data()+*o,sizeof(T));
		if constexpr(std::endian::native==std::endian::big) std::ranges::reverse(b);   // TMS34010 is little-endian
		return std::bit_cast<T>(b);
	}
	template<RamValue T> std::expected<void,MemError> Write(map::BitAddr addr, T v) {
		auto o=Offset(addr,sizeof(T)); if(!o) return std::unexpected(o.error());
		auto b=std::bit_cast<std::array<uint8_t,sizeof(T)>>(v);
		if constexpr(std::endian::native==std::endian::big) std::ranges::reverse(b);
		std::memcpy(ram_.data()+*o,b.data(),sizeof(T)); return {};
	}
	// Follows a 32-bit game pointer and refuses anything outside [lo,hi) - e.g. stale or free objects.
	[[nodiscard]] std::expected<map::BitAddr,MemError> Deref(map::BitAddr ptrAddr, map::BitAddr lo, map::BitAddr hi) const;

	void ApplyCheats(const CheatState& cheats);          // once per 54.7 Hz tick
	[[nodiscard]] int  Stage() const { return Read<uint16_t>(map::Stage).value_or(0); }
	[[nodiscard]] int  Credits() const { return cmos_.size()>map::CmosCredits ? cmos_[map::CmosCredits]&0xff : 0; }
	std::span<const uint8_t> Ram() const { return ram_; }
private:
	[[nodiscard]] std::expected<size_t,MemError> Offset(map::BitAddr a,size_t n) const;
	std::span<uint8_t> ram_; std::span<uint16_t> cmos_;
};
} // namespace t2
