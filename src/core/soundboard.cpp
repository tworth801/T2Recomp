#include "soundboard.hpp"
#include <cmath>
#include <algorithm>
#include <numbers>
void Biquad::lowpass(double fc,double q,double fs,double g){double w=2*std::numbers::pi*std::min(fc,fs*0.45)/fs,al=std::sin(w)/(2*q),c=std::cos(w),a0=1+al;b0=g*(1-c)/2/a0;b1=2*b0;b2=b0;a1=-2*c/a0;a2=(1-al)/a0;}
SoundBoard::SoundBoard():cpu(*this),ym(*this){
	double fs=SampleRate; fl.lowpass(19369,0.9088,fs,-62.0/150); fr=fl; fd.lowpass(14288,0.6971,fs,-1); fo1.lowpass(3442,3.542,fs,1); fo2.lowpass(1791,0.780,fs,1);
}
void SoundBoard::set_roms(std::span<const uint8_t> a,std::span<const uint8_t> b,std::span<const uint8_t> c){m_u3.assign(a.begin(),a.end());m_u12.assign(b.begin(),b.end());m_u13.assign(c.begin(),c.end());}
void SoundBoard::reset(){m_bank=0;m_int=false;m_irqclr=~0ull;m_tmr[0]=m_tmr[1]=~0ull;ym.reset();for(auto&v:m_v)v={};m_okicmd=-1;cpu.reset();}
uint8_t SoundBoard::rd(uint16_t a){
	if(a<0x2000) return m_ram[a];
	if(a>=0xfa8d&&a<=0xfa9c) return m_hidden[a-0xfa8d];
	if(a>=0xc000) return m_u3[0x1c000+(a-0xc000)];
	if(a>=0x4000) return m_u3[(uint32_t(m_bank)*0x8000+(a-0x4000))&0x1ffff];
	switch(a>>10){ case 9: return ym.read(a&1); case 11: return oki_r();
	case 12: cpu.irq=false; m_irqclr=m_now+10000; return m_latch; }
	return 0xff;
}
void SoundBoard::wr(uint16_t a,uint8_t v){
	if(a<0x2000){m_ram[a]=v;return;}
	if(a>=0xfa8d&&a<=0xfa9c){m_hidden[a-0xfa8d]=v;return;}
	switch(a>>10){case 8:m_bank=v&7;break;case 9:ym.write(a&1,v);break;case 10:m_dac=v;break;case 11:oki_w(v);break;case 13:m_okibank=v&7;break;}
}
uint8_t SoundBoard::oki_rom(uint32_t a){
	a&=0x3ffff; if(a>=0x20000) return m_u12[a];            // fixed upper half
	static constexpr struct{uint8_t chip;uint32_t off;} map[8]={{0,0},{0,0},{0,0x20000},{0,0},{1,0x20000},{1,0},{1,0x20000},{1,0}};
	auto m=map[m_okibank]; return (m.chip?m_u13:m_u12)[m.off+a];
}
static const int s_vol[16]={32,22,16,11,8,6,4,3,2,0,0,0,0,0,0,0};
void SoundBoard::oki_w(uint8_t d){
	if(m_okicmd>=0){
		for(int i=0;i<4;i++) if(d&(0x10<<i)){ Voice& v=m_v[i]; if(v.on) continue; uint32_t t=uint32_t(m_okicmd)*8; uint32_t s=0,e=0; for(int k=0;k<3;k++){s=s<<8|oki_rom(t+k);e=e<<8|oki_rom(t+3+k);} s&=0x3ffff;e&=0x3ffff; if(s<e){v={true,s,e,false,-2,0,s_vol[d&15]};} }
		m_okicmd=-1;
	} else if(d&0x80) m_okicmd=d&0x7f;
	else for(int i=0;i<4;i++) if(d&(8<<i)) m_v[i].on=false;
}
uint8_t SoundBoard::oki_r(){uint8_t r=0xf0;for(int i=0;i<4;i++)if(m_v[i].on)r|=1<<i;return r;}
void SoundBoard::oki_clock(){
	static const int idx[8]={-1,-1,-1,-1,2,4,6,8}; static int steps[49]; static bool init=[]{for(int i=0;i<49;i++)steps[i]=int(std::floor(16.0*std::pow(11.0/10.0,i)));return true;}(); (void)init;
	double m=0;
	for(auto&v:m_v) if(v.on){ uint8_t by=oki_rom(v.pos); int n=v.lo?by&15:by>>4; int st=steps[v.step]; int d=st/8; if(n&1)d+=st/4; if(n&2)d+=st/2; if(n&4)d+=st; if(n&8)d=-d;
		v.sig=std::clamp(v.sig+d,-2048,2047); v.step=std::clamp(v.step+idx[n&7],0,48); m+=v.sig*v.vol/32.0/2048.0; if(v.lo&&++v.pos>v.end)v.on=false; v.lo=!v.lo; }
	m_okiout=m;
}
void SoundBoard::sample(){
	ymfm::ym2151::output_data o; ym.generate(&o);
	m_okiphase+=(1000000.0/132.0)/SampleRate; if(m_okiphase>=1){m_okiphase-=1;oki_clock();}
	double L=fl.run(o.data[0]/32768.0*0.934),R=fr.run(o.data[1]/32768.0*0.934);
	double d=(m_dac-128)/128.0*0.489; m_dcy=0.99996*(m_dcy+d-m_dcx);m_dcx=d; d=fd.run(m_dcy);
	double k=fo2.run(fo1.run(m_okiout*0.3115));
	double mix=-(27.0/82)*d-(27.0/47)*k;
	out.push_back(float((mix-27.0/56*L)*1.35)); out.push_back(float((mix-27.0/56*R)*1.35));
}
void SoundBoard::run_until(uint64_t ns){
	const double sp=1e9/SampleRate;
	while(m_now<ns){
		int c=m_halt?16:cpu.step(); m_now+=uint64_t(c)*500;
		if(m_irqclr<=m_now){m_int=false;m_irqclr=~0ull;}
		for(int i=0;i<2;i++) if(m_tmr[i]<=m_now){m_tmr[i]=~0ull;m_engine->engine_timer_expired(uint32_t(i));}
		while(m_nextsample<=double(m_now)){sample();m_nextsample+=sp;}
	}
}
void SoundBoard::reset_line(uint64_t ns,bool on){ if(on==m_halt)return; run_until(ns); m_halt=on; reset(); }
void SoundBoard::write(uint64_t ns,uint16_t d){ run_until(ns); m_latch=uint8_t(d); if(!(d&0x200)){cpu.irq=true;m_int=true;m_irqclr=~0ull;} }
