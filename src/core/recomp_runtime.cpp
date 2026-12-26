// Dispatcher for the generated program. Anything not covered statically falls back to the interpreter.
#include "recomp_ops.hpp"
#include <memory>
extern const RecompEntry recomp_entries[]; extern const unsigned recomp_entry_count;
extern const bool recomp_available=true;
uint64_t recomp_fallback_ops=0;
void recomp_run(Tms34010& c){
	static const std::unique_ptr<RecompFn[]> tab=[]{auto t=std::make_unique<RecompFn[]>(0x80000);for(unsigned i=0;i<recomp_entry_count;i++)t[(recomp_entries[i].pc-0xff800000u)>>4]=recomp_entries[i].fn;return t;}();
	RC& r=static_cast<RC&>(c); r.m_executing=1; r.check_interrupt();
	do{ RecompFn f = r.m_pc>=0xff800000u ? tab[(r.m_pc-0xff800000u)>>4] : nullptr;
		if(f) f(r); else { if(Tms34010::is_hook(r.m_pc)&&r.code_hook())continue; ++recomp_fallback_ops; r.m_ppc=r.m_pc; uint16_t op=r.Tms34010::ROPCODE(); r.execute_op(op); }
	}while(r.m_icount>0);
	r.m_executing=0;
}
