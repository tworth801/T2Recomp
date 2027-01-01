#include "yunit.hpp"
#include <algorithm>
YUnit::YUnit(const RomSet& r):ram(0x10000),rom(0x80000),vram(0x40000+2048),cmos(0x4000),palram(0x2000),own(0x40000+2048){
	for(size_t i=0;i<rom.size();i++) rom[i]=uint16_t(r.main[i*2]|r.main[i*2+1]<<8);
	// 6bpp planar -> chunky
	const size_t chunk=0x200000; gfx.assign(chunk*4+4096,0);
	for(size_t i=0;i<chunk*4;i++){int s=int(2*(i&3));size_t o=i>>2;gfx[i]=uint8_t(((r.gfx[o]>>s)&3)|(((r.gfx[chunk+o]>>s)&3)<<2)|(((r.gfx[chunk*2+o]>>s)&3)<<4));}
	snd.set_roms(r.u3,r.u12,r.u13);
	cpu.m_bus=this;cpu.m_ram=ram.data();cpu.m_rom=rom.data();
	frame.pix.resize(Frame::MaxW*Frame::MaxH); frame.layer.resize(Frame::MaxW*Frame::MaxH);
	reset();
}
void YUnit::reset(){
	std::fill(std::begin(dma),std::end(dma),0);std::fill(ram.begin(),ram.end(),0);std::fill(vram.begin(),vram.end(),0);std::fill(own.begin(),own.end(),0);log.clear();log_base=1;page_mark[0]=page_mark[1]=1;
	prot_res=0;prot_idx=0;cmos_page=0;vbank=autoerase=false;dma_done=~0ull;vcount=0;next_line=now;
	cpu.reset();snd.reset();
}
uint16_t Tms34010::bus_r(uint32_t a){return m_bus->read(a);}
void Tms34010::bus_w(uint32_t a,uint16_t v){m_bus->write(a,v);}
void Tms34010::m_to_shiftreg_cb(uint32_t a,uint16_t* sr){memcpy(sr,&m_bus->vram[(a>>3)&0x3ffff],2048);}
void Tms34010::m_from_shiftreg_cb(uint32_t a,uint16_t* sr){uint32_t o=(a>>3)&0x3ffff;memcpy(&m_bus->vram[o],sr,2048);memset(&m_bus->own[o],0,4096);}
uint16_t YUnit::read(uint32_t a){
	if(a<0x00200000){uint32_t o=(a>>4)*2;return vbank?uint16_t((vram[o]&0xff)|(vram[o+1]<<8)):uint16_t((vram[o]>>8)|(vram[o+1]&0xff00));}
	if(a>=0x02000000&&a<0x06000000){uint32_t o=((a-0x02000000)>>4)*2;return uint16_t(gfx[o]|gfx[o+1]<<8);}
	if((a&0xffff0000)==0x01400000) return cmos[((a>>4)&0xfff)+cmos_page];
	if(a>=0x01800000&&a<0x01820000) return palram[(a>>4)&0x1fff];
	if((a&0xfff7ff00)==0x01a00000&&(a&0xff)<0xa0) return dma[(a>>4)&15];
	switch(a&~15u){
	case 0x01c00000: return in.in0;
	case 0x01c00010: return uint16_t((in.in1&~0x4000)|(snd.irq_state(cpu_now())?0x4000:0));
	case 0x01c00020: return uint16_t(0xff00|((adc&2)?((adc&1)?in.gun_y[1]:in.gun_x[1]):((adc&1)?in.gun_y[0]:in.gun_x[0])));
	case 0x01c00030: return in.dsw;
	case 0x01c00040: case 0x01c00050: return 0xffff;
	case 0x01c00060: case 0x01c00070: return prot_res;
	}
	if(a>=0xc0000000&&a<0xc0000200) return cpu.io_register_r((a>>4)&31);
	return 0;
}
uint16_t Tms34010::io_register_r(uint32_t o){
	if(o==REG_REFCNT) return uint16_t((m_bus->cpu_now()/160/16)&0xfffc);
	if(o==REG_HCOUNT){double p=1.0-double(m_bus->next_line-m_bus->cpu_now())/63250.0; int t=m_IOregs[REG_HTOTAL]+1; int r=int(p*t)+m_IOregs[REG_HEBLNK]; return uint16_t(r>t?r-t:r);}
	if(o==REG_INTPEND){uint16_t r=m_IOregs[o]; if(m_IOregs[REG_VCOUNT]+1==m_IOregs[REG_DPYINT]&&m_bus->next_line-m_bus->cpu_now()<600) r|=TMS34010_DI; return r;}
	return m_IOregs[o];
}
void YUnit::write(uint32_t a,uint16_t v){
	if(a<0x00200000){uint32_t o=(a>>4)*2; own[o]=own[o+1]=(next_id()-1)|CpuBit;
		if(vbank){vram[o]=uint16_t((v&0xff)|(dma[8]<<8));vram[o+1]=uint16_t((v>>8)|(dma[8]&0xff00));}
		else{vram[o]=uint16_t((vram[o]&0xff)|(v<<8));vram[o+1]=uint16_t((vram[o+1]&0xff)|(v&0xff00));}
		return;}
	if((a&0xffff0000)==0x01400000){cmos[((a>>4)&0xfff)+cmos_page]=v;return;}
	if(a>=0x01800000&&a<0x01820000){palram[(a>>4)&0x1fff]=v;pens[(a>>4)&0xfff]=v;return;}   // colour RAM is mirrored every 4096 pens
	if((a&0xfff7ff00)==0x01a00000&&(a&0xff)<0xa0){int r=(a>>4)&15;dma[r]=v;if(r==0){cpu.set_irq0(false);if(v&0x8000)dma_go(v);}return;}
	if((a&~31u)==0x01c00060){static const uint16_t seq[3]={0x4000,0xf000,0xa000};v&=0xf00;prot_seq[0]=prot_seq[1];prot_seq[1]=prot_seq[2];prot_seq[2]=v;
		if(prot_seq[0]==0xf00&&prot_seq[1]==0xf00&&prot_seq[2]==0xf00)prot_idx=0;
		if((prot_seq[1]&0x800)&&!(prot_seq[2]&0x800)){prot_res=prot_idx<3?seq[prot_idx]:0;prot_idx++;}return;}
	if((a&~31u)==0x01e00000){
		if((v&0xc00)==0x400) for(int i=0;i<8;i++)flash[i]=v>>i&1;
		if((v&0xc00)==0x800){recoil[0]=v&1;recoil[1]=v&2;}
		if(!(a&16))adc=uint8_t((v>>12)&3);
		uint64_t t=cpu_now(); snd.reset_line(t,!(v&0x100)); if(!sound_filter||!sound_filter(v))snd.write(t,v); if(on_sound)on_sound(v); return;}
	if((a&~31u)==0x01f00000){cmos_page=uint32_t((v>>6)&3)*0x1000;vbank=v>>5&1;autoerase=!(v>>4&1);return;}
	if(a>=0xc0000000&&a<0xc0000200){cpu.io_register_w((a>>4)&31,v);return;}
}
void YUnit::dma_draw(uint16_t cmd,int x,int y,int w,int h,uint32_t off,int rb,uint16_t pal,uint8_t col){
	const int dx=(cmd&0x10)?-1:1; cmd&=15; const uint16_t cv=pal|col; const uint32_t id=next_id()-1;
	for(int r=0;r<h;r++,off+=rb){ if(off>=0x800000&&cmd<0xc)continue; uint16_t* d=&vram[((y+r)&511)*512]; uint32_t* ow=&own[((y+r)&511)*512]; int tx=x; const uint8_t* s=&gfx[off<0x800000?off:0];
		const bool dz=cmd&1,cz=cmd&4,dn=cmd&2,cn=cmd&8;
		for(int i=0;i<w;i++,tx+=dx){uint8_t p=(cmd>=0xc)?1:s[i]; if(cmd>=0xc){d[tx]=cv;ow[tx]=id;}
			else if(!p){if(cz){d[tx]=cv;ow[tx]=id;}else if(dz){d[tx]=pal;ow[tx]=id;}}
			else{if(cn){d[tx]=cv;ow[tx]=id;}else if(dn){d[tx]=pal|p;ow[tx]=id;}} } }
}
void YUnit::dma_go(uint16_t cmd){
	int rb=int16_t(dma[1]),x=int16_t(dma[4]),y=int16_t(dma[5]),w=dma[6],h=dma[7]; uint32_t g=dma[2]|uint32_t(dma[3])<<16; uint16_t pal=uint16_t(dma[8]<<8);
	Blit b{0,int16_t(x),int16_t(y),uint16_t(w),uint16_t(h),0,pal,uint8_t(dma[9]),uint8_t(cmd)};
	if(cmd&0x10){g-=(w-1)*8;rb=(rb-w+3)&~3;x+=w-1;} else rb=(rb+w+3)&~3;
	if(g>=0x02000000) g-=0x02000000; uint32_t off=g>>3; b.gfx=off;b.rowbytes=int16_t(rb);
	if(log.size()>30000){ uint32_t keep=std::min(page_mark[0],page_mark[1]); if(keep>log_base+20000||log.size()>60000){ size_t n=log.size()>60000?log.size()/2:keep-log_base; log.erase(log.begin(),log.begin()+ptrdiff_t(n)); log_base+=uint32_t(n); } }
	log.push_back(b);
	if(h>512)h=512;                        // rows wrap modulo 512: page 0 starts at row -1 == 511
	if(!(cmd&0x10)){if(x<0){w+=x;off+=uint32_t(-x);x=0;}if(x+w>512)w=512-x;}
	else{if(x>=512){w-=x-511;off+=uint32_t(x-511);x=511;}if(x-w+1<0)w=x+1;}   // MAME drops column 0 here (off by one)
	if(w<0)w=0; if(h<0)h=0;
	dma_draw(cmd,x,y,w,h,off,rb,pal,uint8_t(dma[9]));
	int tw=w; if(wide_margin){ int l=(cmd&0x10)?x-w+1:x; tw=std::max(0,std::min(l+w,404)-std::max(l,0)); }   // extra columns must not slow the game down
	dma_done=cpu_now()+41ull*uint64_t(tw)*uint64_t(h);
	if(dma_done<now){ // shorten the running slice so the completion IRQ is on time
		int cut=int((now-dma_done)/160); cpu.m_icount-=cut; now-=uint64_t(cut)*160; }
}
void YUnit::draw_line(int sl){
	int heb=cpu.m_IOregs[REG_HEBLNK]*2,hsb=cpu.m_IOregs[REG_HSBLNK]*2,veb=cpu.m_IOregs[REG_VEBLNK]; int y=sl-veb; if(y<0||y>=Frame::MaxH)return; int w=std::clamp(hsb-heb,0,512);
	uint16_t dpy=cpu.m_IOregs[REG_DPYADR]; if(!(cpu.m_IOregs[REG_DPYCTL]&0x400))dpy^=0xfffc; int row=dpy>>4; int col=((((dpy&0x7c)<<4)|(cpu.m_IOregs[REG_DPYTAP]&0x3fff))<<1);
	frame.width=w; uint16_t* d=&frame.pix[y*Frame::MaxW]; bool en=cpu.m_IOregs[REG_DPYCTL]&0x8000;
	const uint16_t* s=&vram[(row<<9)&0x3fe00]; const uint32_t* o=&own[(row<<9)&0x3fe00];
	if(y==0){frame.row0=row&511;frame.col0=col&511;}
	for(int x=0;x<w;x++){uint16_t p=en?s[(col+x)&511]:0; d[x]=uint16_t(((p&0xc000)>>8)|(p&0xf3f));}
	if(capture){ // which pixels does this frame's own blit list not explain?
		const uint32_t mark=page_mark[row==((frame.row0+y)&511)&&frame.row0>=128&&frame.row0<384?1:0]; uint16_t* m=&frame.layer[y*Frame::MaxW];
		for(int x=0;x<w;x++){uint32_t k=o[(col+x)&511],id=k&~CpuBit; m[x]= !en||id<mark||((k&CpuBit)&&id+1==mark) ? uint16_t(d[x]|Frame::LayerBelow) : (k&CpuBit) ? uint16_t(d[x]|Frame::LayerAbove) : 0; } }
	int er=row-1; if(autoerase&&er>=0&&er<510){memcpy(&vram[512*er],&vram[512*(510+(er&1))],1024);memset(&own[512*er],0,2048);}
}
void YUnit::scanline(){
	auto*r=cpu.m_IOregs; int vs=r[REG_VSBLNK],ve=r[REG_VEBLNK],vt=r[REG_VTOTAL]; r[REG_VCOUNT]=uint16_t(vcount);
	if((r[REG_DPYCTL]&0x8000)&&vcount==r[REG_DPYINT]) r[REG_INTPEND]|=TMS34010_DI;
	if(vcount==vs){r[REG_DPYADR]=r[REG_DPYSTRT];}
	if(vcount>=ve&&vcount<vs){ draw_line(vcount); uint16_t d=r[REG_DPYADR]; if(!(d&3))d=uint16_t(((d&0xfffc)-(r[REG_DPYCTL]&0x3fc))|(r[REG_DPYSTRT]&3)); else d=uint16_t((d&0xfffc)|((d-1)&3)); r[REG_DPYADR]=d; }
	int total=vt>0?vt:288; int end=vt>0?vs:256;
	if(vcount==end){frame.height=std::clamp(vs-ve,0,Frame::MaxH);finish_frame();}
	if(++vcount>total)vcount=0;
	double lt=(vt>0&&r[REG_HTOTAL]>0)?(r[REG_HTOTAL]+1)*250.0:63250.0; line_frac+=lt; uint64_t n=uint64_t(line_frac); line_frac-=double(n); next_line+=n;
}
void YUnit::finish_frame(){
	if(capture){
		const int pg=frame.row0>=128&&frame.row0<384?1:0; const int top=frame.row0>=384?frame.row0-512:frame.row0; frame.blits.clear();
		for(uint32_t i=std::max(page_mark[pg],log_base);i<next_id();i++){ Blit b=log[i-log_base]; if((b.y>=254?1:0)!=pg||!b.w||!b.h)continue; b.y=int16_t(b.y-top); b.x=int16_t(b.x-frame.col0); frame.blits.push_back(b); }
		page_mark[pg]=next_id(); }
	frame.pal=pens; frame.number=++frames;
	if(on_vblank)on_vblank(*this);
	frame_done=true;
}
void YUnit::run_slice(){
	uint64_t t=std::min(next_line,dma_done);
	if(now<t){ int c=int((t-now+159)/160); cpu.m_icount=c; now+=uint64_t(c)*160; if(recompiled&&recomp_available)recomp_run(cpu);else cpu.run_interpreter();
		if(cpu.m_icount<0){now+=uint64_t(-cpu.m_icount)*160;} cpu.m_icount=0; }
	if(dma_done<=now){dma_done=~0ull;dma[0]&=0x7fff;cpu.set_irq0(true);}
	while(next_line<=now)scanline();
}
void YUnit::run_frame(){frame_done=false;while(!frame_done)run_slice();snd.run_until(now);}

std::vector<uint16_t> compose(const Frame& f,const std::vector<uint8_t>& gfx){
	std::vector<uint16_t> c(Frame::MaxW*Frame::MaxH,0); auto pen=[](uint16_t p){return uint16_t(((p&0xc000)>>8)|(p&0xf3f));};
	for(size_t i=0;i<c.size();i++) if(f.layer[i]&Frame::LayerBelow) c[i]=f.layer[i]&0xfff;
	for(const Blit& b:f.blits){ const int cm=b.cmd&15; for(int y=0;y<b.h;y++){ int ty=b.y+y; if(ty<0||ty>=f.height)continue; for(int x=0;x<b.w;x++){ int tx=(b.cmd&16)?b.x+b.w-1-x:b.x+x; if(tx<0||tx>=f.width)continue;
		uint8_t p=gfx[(b.gfx+uint32_t(y*b.rowbytes+x))&0x7fffff]; uint16_t v; if(cm>=12)v=b.pal|b.color; else if(!p){if(cm&4)v=b.pal|b.color;else if(cm&1)v=b.pal;else continue;}else{if(cm&8)v=b.pal|b.color;else if(cm&2)v=b.pal|p;else continue;} c[ty*Frame::MaxW+tx]=pen(v); } } }
	for(size_t i=0;i<c.size();i++) if(f.layer[i]&Frame::LayerAbove) c[i]=f.layer[i]&0xfff;
	return c;
}
