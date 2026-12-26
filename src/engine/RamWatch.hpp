// RamWatch.hpp - "what changed?" memory scanner for verifying addresses on other ROM revisions.
#pragma once
#include "T2MemoryMap.hpp"
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <string>
#include <vector>
namespace t2 {
class RamWatch {
public:
	enum class Width  { U8=1, U16=2, U32=4 };
	enum class Filter { Changed, Unchanged, Increased, Decreased, EqualTo, DecreasedBy };
	struct Entry { map::BitAddr addr; Width width; std::string label; std::optional<uint32_t> frozen; };

	void Begin(std::span<const uint8_t> ram, Width w) {
		width_=w; prev_.assign(ram.begin(),ram.end()); hits_.clear(); const uint32_t n=uint32_t(w);
		for(uint32_t o=0;o+n<=prev_.size();o+=n) hits_.push_back(o);
	}
	void Narrow(std::span<const uint8_t> ram, Filter f, uint32_t arg=0) {
		std::erase_if(hits_,[&](uint32_t o){ const uint32_t a=Get(prev_,o,width_), b=Get(ram,o,width_);
			switch(f){ case Filter::Changed: return a==b; case Filter::Unchanged: return a!=b; case Filter::Increased: return b<=a; case Filter::Decreased: return b>=a;
				case Filter::EqualTo: return b!=arg; case Filter::DecreasedBy: return a-b!=arg; } return true; });
		prev_.assign(ram.begin(),ram.end());
	}
	void Reset() { hits_.clear(); prev_.clear(); }
	[[nodiscard]] bool Active() const { return !prev_.empty(); }
	[[nodiscard]] std::span<const uint32_t> Hits() const { return hits_; }          // byte offsets
	[[nodiscard]] Width CurrentWidth() const { return width_; }
	[[nodiscard]] static map::BitAddr ToBitAddr(uint32_t off) { return map::RamBase+(off<<3); }
	[[nodiscard]] static uint32_t Get(std::span<const uint8_t> r,uint32_t o,Width w) { uint32_t v=0; for(uint32_t i=0;i<uint32_t(w);i++) v|=uint32_t(r[o+i])<<(8*i); return v; }

	std::vector<Entry> watches;
	template<class Bridge> void ApplyFrozen(Bridge& m) const {
		for(auto&e:watches) if(e.frozen) switch(e.width){ case Width::U8:(void)m.template Write<uint8_t>(e.addr,uint8_t(*e.frozen));break; case Width::U16:(void)m.template Write<uint16_t>(e.addr,uint16_t(*e.frozen));break; case Width::U32:(void)m.template Write<uint32_t>(e.addr,*e.frozen);break; }
	}
private:
	Width width_=Width::U16; std::vector<uint8_t> prev_; std::vector<uint32_t> hits_;
};
} // namespace t2
