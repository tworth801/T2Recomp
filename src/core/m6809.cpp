#include "m6809.hpp"
void M6809::reset(){dp=0;cc=I|F;wait_sync=wait_cwai=false;irq=firq=false;pc=r16(0xfffe);}
uint8_t M6809::add8(uint8_t p,uint8_t q,int c){int r=p+q+c;fl(H,(p^q^r)&0x10);fl(C,r&0x100);fl(V,(~(p^q)&(p^r))&0x80);nz8(uint8_t(r));return uint8_t(r);}
uint8_t M6809::sub8(uint8_t p,uint8_t q,int c){int r=p-q-c;fl(C,r&0x100);fl(V,((p^q)&(p^r))&0x80);nz8(uint8_t(r));return uint8_t(r);}
uint16_t M6809::sub16(uint16_t p,uint16_t q){int r=p-q;fl(C,r&0x10000);fl(V,((p^q)&(p^r))&0x8000);nz16(uint16_t(r));return uint16_t(r);}
uint16_t M6809::add16(uint16_t p,uint16_t q){int r=p+q;fl(C,r&0x10000);fl(V,(~(p^q)&(p^r))&0x8000);nz16(uint16_t(r));return uint16_t(r);}
uint16_t M6809::ea_idx(){
	uint8_t p=f8(); uint16_t* r=ireg((p>>5)&3); uint16_t ea;
	if(!(p&0x80)){int o=p&0x1f; if(o&0x10)o-=32; cyc+=1; return uint16_t(*r+o);}
	switch(p&0x0f){
	case 0: ea=*r; *r+=1; cyc+=2; return ea;
	case 1: ea=*r; *r+=2; cyc+=3; break;
	case 2: *r-=1; cyc+=2; return *r;
	case 3: *r-=2; ea=*r; cyc+=3; break;
	case 4: ea=*r; break;
	case 5: ea=uint16_t(*r+int8_t(b)); cyc+=1; break;
	case 6: ea=uint16_t(*r+int8_t(a)); cyc+=1; break;
	case 8: {int8_t o=int8_t(f8()); ea=uint16_t(*r+o); cyc+=1; break;}
	case 9: {uint16_t o=f16(); ea=uint16_t(*r+o); cyc+=4; break;}
	case 11: ea=uint16_t(*r+D()); cyc+=4; break;
	case 12: {int8_t o=int8_t(f8()); ea=uint16_t(pc+o); cyc+=1; break;}
	case 13: {uint16_t o=f16(); ea=uint16_t(pc+o); cyc+=5; break;}
	case 15: ea=f16(); cyc+=2; break;
	default: ea=*r; break;
	}
	if(p&0x10){ea=r16(ea);cyc+=3;}
	return ea;
}
uint8_t M6809::rmw(int op,uint8_t v){
	uint8_t r=v;
	switch(op){
	case 0x0: case 0x1: r=sub8(0,v,0); break;
	case 0x3: r=uint8_t(~v); nz8(r); fl(V,0); fl(C,1); break;
	case 0x4: fl(C,v&1); r=v>>1; nz8(r); break;
	case 0x6: r=uint8_t(v>>1|(cc&C)<<7); fl(C,v&1); nz8(r); break;
	case 0x7: fl(C,v&1); r=uint8_t(v>>1|(v&0x80)); nz8(r); break;
	case 0x8: fl(C,v&0x80); r=uint8_t(v<<1); fl(V,(v^r)&0x80); nz8(r); break;
	case 0x9: r=uint8_t(v<<1|(cc&C)); fl(C,v&0x80); fl(V,(v^r)&0x80); nz8(r); break;
	case 0xa: fl(V,v==0x80); r=uint8_t(v-1); nz8(r); break;
	case 0xc: fl(V,v==0x7f); r=uint8_t(v+1); nz8(r); break;
	case 0xd: nz8(v); fl(V,0); break;
	case 0xf: r=0; cc=(cc&~(N|V|C))|Z; break;
	}
	return r;
}
bool M6809::cond(int n){
	bool c=cc&C,v=cc&V,z=cc&Z,g=cc&N,r=true;
	switch(n>>1){case 0:r=true;break;case 1:r=!(c||z);break;case 2:r=!c;break;case 3:r=!z;break;case 4:r=!v;break;case 5:r=!g;break;case 6:r=(g==v);break;case 7:r=(g==v)&&!z;break;}
	return (n&1)?!r:r;
}
void M6809::psh(uint16_t& sp,uint16_t o,uint8_t m){
	if(m&0x80){push16(sp,pc);cyc+=2;} if(m&0x40){push16(sp,o);cyc+=2;} if(m&0x20){push16(sp,y);cyc+=2;} if(m&0x10){push16(sp,x);cyc+=2;}
	if(m&8){push8(sp,dp);cyc++;} if(m&4){push8(sp,b);cyc++;} if(m&2){push8(sp,a);cyc++;} if(m&1){push8(sp,cc);cyc++;}
}
void M6809::pul(uint16_t& sp,uint16_t& o,uint8_t m){
	if(m&1){cc=pull8(sp);cyc++;} if(m&2){a=pull8(sp);cyc++;} if(m&4){b=pull8(sp);cyc++;} if(m&8){dp=pull8(sp);cyc++;}
	if(m&0x10){x=pull16(sp);cyc+=2;} if(m&0x20){y=pull16(sp);cyc+=2;} if(m&0x40){o=pull16(sp);cyc+=2;} if(m&0x80){pc=pull16(sp);cyc+=2;}
}
uint16_t M6809::rget(int n){switch(n){case 0:return D();case 1:return x;case 2:return y;case 3:return u;case 4:return s;case 5:return pc;case 8:return uint16_t(0xff00|a);case 9:return uint16_t(0xff00|b);case 10:return uint16_t(cc<<8|cc);case 11:return uint16_t(dp<<8|dp);}return 0xffff;}
void M6809::rset(int n,uint16_t v){switch(n){case 0:setD(v);break;case 1:x=v;break;case 2:y=v;break;case 3:u=v;break;case 4:s=v;break;case 5:pc=v;break;case 8:a=uint8_t(v);break;case 9:b=uint8_t(v);break;case 10:cc=uint8_t(v);break;case 11:dp=uint8_t(v);break;}}
void M6809::interrupt(uint16_t vec,bool full,uint8_t mask){
	if(!wait_cwai){ if(full){cc|=E;psh(s,u,0xff);}else{cc&=~E;push16(s,pc);push8(s,cc);} cyc+=full?7:7; }
	wait_cwai=wait_sync=false; cc|=mask; pc=r16(vec);
}
int M6809::step(){
	cyc=0;
	if(wait_sync&&(irq||firq)) wait_sync=false;
	if(firq&&!(cc&F)){interrupt(0xfff6,false,I|F);return cyc?cyc:7;}
	if(irq&&!(cc&I)){interrupt(0xfff8,true,I);return cyc?cyc:7;}
	if(wait_sync||wait_cwai) return 2;
	page(0,f8());
	return cyc;
}
void M6809::page(int pg,uint8_t op){
	int hi=op>>4, lo=op&15;
	if(hi==0||hi==6||hi==7){
		uint16_t ea; if(hi==0){ea=uint16_t(dp<<8|f8());cyc+=6;}else if(hi==6){cyc+=6;ea=ea_idx();}else{ea=f16();cyc+=7;}
		if(lo==0xe){pc=ea;cyc-=3;return;}
		uint8_t v=(lo==0xf)?0:r8(ea); uint8_t r=rmw(lo,v); if(lo!=0xd) w8(ea,r); return;
	}
	if(hi==4||hi==5){uint8_t& r=hi==4?a:b; r=rmw(lo,r); cyc+=2; return;}
	if(hi==2){ if(pg){int16_t o=int16_t(f16());cyc+=5;if(cond(lo)){pc+=o;cyc++;}}else{int8_t o=int8_t(f8());cyc+=3;if(cond(lo))pc+=o;} return; }
	if(hi==1) switch(lo){
		case 0: case 1: cyc+=1; page(lo+1,f8()); return;
		case 2: cyc+=2; return;
		case 3: wait_sync=true; cyc+=2; return;
		case 6: {int16_t o=int16_t(f16());pc+=o;cyc+=5;return;}
		case 7: {int16_t o=int16_t(f16());push16(s,pc);pc+=o;cyc+=9;return;}
		case 9: {uint8_t c=0,m=a>>4,l=a&15; if(l>9||(cc&H))c|=6; if(m>9||(cc&C)||(m>8&&l>9))c|=0x60; int r=a+c; if(r&0x100)cc|=C; a=uint8_t(r);nz8(a);fl(V,0);cyc+=2;return;}
		case 0xa: cc|=f8();cyc+=3;return;
		case 0xc: cc&=f8();cyc+=3;return;
		case 0xd: a=(b&0x80)?0xff:0;nz16(D());cyc+=2;return;
		case 0xe: {uint8_t p=f8();uint16_t t=rget(p>>4),q=rget(p&15);rset(p&15,t);rset(p>>4,q);cyc+=8;return;}
		case 0xf: {uint8_t p=f8();rset(p&15,rget(p>>4));cyc+=6;return;}
		default: cyc+=2; return;
	}
	if(hi==3) switch(lo){
		case 0: cyc+=4;x=ea_idx();fl(Z,!x);return; case 1: cyc+=4;y=ea_idx();fl(Z,!y);return;
		case 2: cyc+=4;s=ea_idx();return; case 3: cyc+=4;u=ea_idx();return;
		case 4: cyc+=5;{uint8_t m=f8();psh(s,u,m);}return; case 5: cyc+=5;{uint8_t m=f8();pul(s,u,m);}return;
		case 6: cyc+=5;{uint8_t m=f8();psh(u,s,m);}return; case 7: cyc+=5;{uint8_t m=f8();pul(u,s,m);}return;
		case 9: pc=pull16(s);cyc+=5;return; case 0xa: x+=b;cyc+=3;return;
		case 0xb: cyc+=6; cc=pull8(s); if(cc&E){cyc+=9;a=pull8(s);b=pull8(s);dp=pull8(s);x=pull16(s);y=pull16(s);u=pull16(s);} pc=pull16(s); return;
		case 0xc: cc&=f8(); cc|=E; psh(s,u,0xff); wait_cwai=true; cyc+=8; return;
		case 0xd: {uint16_t r=uint16_t(a*b);setD(r);fl(Z,!r);fl(C,r&0x80);cyc+=11;return;}
		case 0xf: {cc|=E;psh(s,u,0xff);if(!pg)cc|=I|F;pc=r16(pg==0?0xfffa:pg==1?0xfff4:0xfff2);cyc+=7;return;}
		default: cyc+=2; return;
	}
	// 0x80-0xff : ALU / load / store
	bool B=op&0x40; int mode=(op>>4)&3; uint8_t& R=B?b:a;
	bool wide = lo==3||lo==0xc||lo==0xe||(lo==0xd&&(B||mode==0))||lo==0xf&&true;
	if(lo==0xd&&!B&&mode==0){int8_t o=int8_t(f8());push16(s,pc);pc+=o;cyc+=7;return;}      // BSR
	uint16_t ea=0; 
	if(mode==0){ea=pc;pc+=wide?2:1;cyc+=2;} else if(mode==1){ea=uint16_t(dp<<8|f8());cyc+=4;} else if(mode==2){cyc+=4;ea=ea_idx();} else {ea=f16();cyc+=5;}
	switch(lo){
	case 0: R=sub8(R,r8(ea),0);break; case 1: sub8(R,r8(ea),0);break; case 2: R=sub8(R,r8(ea),cc&C);break;
	case 3: cyc+=2; if(pg==1)sub16(D(),r16(ea)); else if(pg==2)sub16(u,r16(ea)); else setD(B?add16(D(),r16(ea)):sub16(D(),r16(ea))); break;
	case 4: R&=r8(ea);nz8(R);fl(V,0);break; case 5: nz8(R&r8(ea));fl(V,0);break; case 6: R=r8(ea);nz8(R);fl(V,0);break;
	case 7: w8(ea,R);nz8(R);fl(V,0);break; case 8: R^=r8(ea);nz8(R);fl(V,0);break; case 9: R=add8(R,r8(ea),cc&C);break;
	case 0xa: R|=r8(ea);nz8(R);fl(V,0);break; case 0xb: R=add8(R,r8(ea),0);break;
	case 0xc: if(B){setD(r16(ea));nz16(D());fl(V,0);cyc+=1;}else{cyc+=2;sub16(pg==0?x:pg==1?y:s,r16(ea));} break;
	case 0xd: if(B){w16(ea,D());nz16(D());fl(V,0);cyc+=1;}else{push16(s,pc);pc=ea;cyc+=3;} break;
	case 0xe: {uint16_t v=r16(ea);nz16(v);fl(V,0);cyc+=1; if(B){(pg?s:u)=v;}else{(pg?y:x)=v;} break;}
	case 0xf: {uint16_t v=B?(pg?s:u):(pg?y:x);w16(ea,v);nz16(v);fl(V,0);cyc+=1;break;}
	}
}
