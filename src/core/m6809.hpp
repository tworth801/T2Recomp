// Compact MC6809E core for the Williams/Midway ADPCM sound board.
#pragma once
#include <cstdint>
class M6809 {
public:
	struct Bus { virtual uint8_t rd(uint16_t a)=0; virtual void wr(uint16_t a,uint8_t v)=0; virtual ~Bus()=default; };
	explicit M6809(Bus& b):bus(b){}
	void reset();
	int  step();                       // executes one instruction, returns cycles (E clocks)
	bool irq=false, firq=false;
	uint16_t pc=0;
private:
	Bus& bus; uint8_t a=0,b=0,dp=0,cc=0x50; uint16_t x=0,y=0,u=0,s=0; int cyc=0; bool wait_sync=false,wait_cwai=false;
	enum{C=1,V=2,Z=4,N=8,I=16,H=32,F=64,E=128};
	uint8_t  r8(uint16_t p){return bus.rd(p);}  void w8(uint16_t p,uint8_t v){bus.wr(p,v);}
	uint16_t r16(uint16_t p){uint8_t h=r8(p);return uint16_t(h<<8|r8(uint16_t(p+1)));}
	void     w16(uint16_t p,uint16_t v){w8(p,uint8_t(v>>8));w8(uint16_t(p+1),uint8_t(v));}
	uint8_t  f8(){return r8(pc++);} uint16_t f16(){uint16_t v=r16(pc);pc+=2;return v;}
	uint16_t D()const{return uint16_t(a<<8|b);} void setD(uint16_t v){a=uint8_t(v>>8);b=uint8_t(v);}
	void push8(uint16_t& p,uint8_t v){w8(--p,v);} void push16(uint16_t& p,uint16_t v){push8(p,uint8_t(v));push8(p,uint8_t(v>>8));}
	uint8_t pull8(uint16_t& p){return r8(p++);} uint16_t pull16(uint16_t& p){uint16_t v=r16(p);p+=2;return v;}
	void fl(uint8_t m,bool v){cc=v?cc|m:cc&~m;}
	void nz8(uint8_t v){fl(N,v&0x80);fl(Z,!v);} void nz16(uint16_t v){fl(N,v&0x8000);fl(Z,!v);}
	uint16_t ea_idx(); uint16_t* ireg(int n){return n==0?&x:n==1?&y:n==2?&u:&s;}
	uint8_t add8(uint8_t p,uint8_t q,int c); uint8_t sub8(uint8_t p,uint8_t q,int c); uint16_t sub16(uint16_t p,uint16_t q); uint16_t add16(uint16_t p,uint16_t q);
	uint8_t rmw(int op,uint8_t v); bool cond(int n);
	void psh(uint16_t& sp,uint16_t other,uint8_t m); void pul(uint16_t& sp,uint16_t& other,uint8_t m);
	uint16_t rget(int n); void rset(int n,uint16_t v); void interrupt(uint16_t vec,bool full,uint8_t mask);
	void page(int pg,uint8_t op);
};
