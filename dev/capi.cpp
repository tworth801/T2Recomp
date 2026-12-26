#include "@T2@/src/core/yunit.hpp"
#include <cstring>
extern std::vector<bool> g_trace; extern uint32_t g_watch; 
extern "C"{
YUnit* t2_new(const char*p){std::string e;auto r=load_romset(p,e);if(!e.empty())return nullptr;return new YUnit(r);}
void* t2_ram(YUnit*m){return m->ram.data();} void* t2_cmos(YUnit*m){return m->cmos.data();} void* t2_vram(YUnit*m){return m->vram.data();} void* t2_rom(YUnit*m){return m->rom.data();}
void* t2_pix(YUnit*m){return m->frame.pix.data();} void* t2_pal(YUnit*m){return m->frame.pal.data();} int t2_w(YUnit*m){return m->frame.width;} int t2_h(YUnit*m){return m->frame.height;}
void t2_in(YUnit*m,int a,int b,int x,int y,int x2,int y2){m->in.in0=a;m->in.in1=b;m->in.gun_x[0]=x;m->in.gun_y[0]=y;m->in.gun_x[1]=x2;m->in.gun_y[1]=y2;}
void t2_frame(YUnit*m){m->run_frame();m->snd.out.clear();}
void* t2_dma(YUnit*m);
int t2_iorg(YUnit*m,int r){return m->cpu.m_IOregs[r];}
void t2_tracedump(const char*n){FILE*o=fopen(n,"w");for(size_t i=0;i<g_trace.size();i++)if(g_trace[i])fprintf(o,"%08x\n",unsigned(0xff800000u+i*16));fclose(o);}
struct ST{std::vector<uint8_t> d;};
void t2_watch(uint32_t a){g_watch=a;}
}
extern "C" void t2_traceclear(){std::fill(g_trace.begin(),g_trace.end(),false);}

extern uint32_t g_stop; extern "C" void t2_stop(uint32_t a){g_stop=a;}

extern "C" void t2_aim(YUnit*m,int on,int x){m->cpu.wide_aim=on;m->cpu.aim_x[0]=int16_t(x);}

extern int g_hit[3][3],g_last[3]; extern "C" int* t2_hits(){return &g_hit[0][0];} extern "C" int* t2_last(){return g_last;}

extern int g_obj[8]; extern "C" int* t2_obj(){return g_obj;}

extern "C" void t2_dsw(YUnit*m,int v){m->in.dsw=uint16_t(v);}
