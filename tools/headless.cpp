// headless <rom> <frames> [script] [interp]   script lines: "<frame> key value"  / "shot <frame> file"
#include "yunit.hpp"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <iostream>
#include <algorithm>
extern std::vector<bool> g_trace;
static void shot(const Frame&f,const std::string&n){std::ofstream o(n,std::ios::binary);o<<"P6\n"<<f.width<<" "<<f.height<<"\n255\n";for(int y=0;y<f.height;y++)for(int x=f.width-1;x>=0;x--){uint16_t c=f.pal[f.pix[y*512+x]&0xfff];auto e=[](int v){return char(v<<3|v>>2);};o.put(e(c>>10&31)).put(e(c>>5&31)).put(e(c&31));}}
int main(int c,char**v){std::string err;auto r=load_romset(v[1],err);if(!err.empty()){puts(err.c_str());return 1;}YUnit m(r);int n=atoi(v[2]);
 std::multimap<int,std::string> sc;if(c>3){std::ifstream s(v[3]);std::string l;while(std::getline(s,l)){std::istringstream i(l);int f;if(i>>f){std::string q;std::getline(i,q);sc.emplace(f,q);}}}
 if(c>4&&std::string(v[4])=="interp")m.recompiled=false; if(getenv("CMOS")){std::ifstream i(getenv("CMOS"),std::ios::binary);i.read((char*)m.cmos.data(),0x8000);} uint64_t h=1469598103934665603ull;
 for(int f=1;f<=n;f++){auto g=sc.equal_range(f);for(auto i=g.first;i!=g.second;++i){std::istringstream s(i->second);std::string k,a;s>>k>>a;auto num=[&]{return (unsigned)strtoul(a.c_str(),0,0);};if(k=="in0")m.in.in0=num();if(k=="in1")m.in.in1=num();if(k=="dsw")m.in.dsw=num();if(k=="gx1"||k=="gx")m.in.gun_x[0]=num();if(k=="gy1"||k=="gy")m.in.gun_y[0]=num();if(k=="gx2")m.in.gun_x[1]=num();if(k=="gy2")m.in.gun_y[1]=num();if(k=="cmos"){std::ofstream o(a,std::ios::binary);o.write((char*)m.cmos.data(),0x8000);}if(k=="gx2")m.in.gun_x[1]=num();if(k=="gy2")m.in.gun_y[1]=num();if(k=="savecmos"){std::ofstream o(a,std::ios::binary);o.write((char*)m.cmos.data(),0x8000);}if(k=="loadcmos"){std::ifstream o(a,std::ios::binary);o.read((char*)m.cmos.data(),0x8000);}if(k=="shot")shot(m.frame,a);if(k=="aim"){m.cpu.wide_aim=true;m.cpu.aim_x[0]=int16_t(atoi(a.c_str()));}if(k=="cpoke"){std::string b;s>>b;m.cmos[num()]=strtoul(b.c_str(),0,0);}if(k=="poke"){std::string b;s>>b;m.poke16(num(),strtoul(b.c_str(),0,0));}if(k=="rompoke"){std::string b;s>>b;m.rom[(num()-0xff800000u)>>4]=(uint16_t)strtoul(b.c_str(),0,0);}if(k=="ram"){std::ofstream o(a,std::ios::binary);o.write((char*)m.ram.data(),0x20000);}}
  m.run_frame();if(getenv("COMPOSE")){static long bad=0,fr=0;auto cc=compose(m.frame,m.gfx);int n1=0,la=0;for(int y=0;y<m.frame.height;y++)for(int x=0;x<m.frame.width;x++){n1+=cc[y*512+x]!=m.frame.pix[y*512+x];la+=m.frame.layer[y*512+x]!=0;}bad+=n1>0;fr++;if(n1>0&&bad<6){printf("f%d mismatch %d blits %zu row0 %d:",f,n1,m.frame.blits.size(),m.frame.row0);int k=0;for(int y=0;y<m.frame.height&&k<5;y++)for(int x=0;x<m.frame.width&&k<5;x++)if(cc[y*512+x]!=m.frame.pix[y*512+x]){printf(" (%d,%d c%03x p%03x L%04x)",x,y,cc[y*512+x],m.frame.pix[y*512+x],m.frame.layer[y*512+x]);k++;}puts("");}if(f==n)printf("compose: %ld of %ld frames differ; layer px %d blits %zu\n",bad,fr,la,m.frame.blits.size());}for(int y=0;y<m.frame.height;y++)for(int x=0;x<m.frame.width;x++){h^=m.frame.pal[m.frame.pix[y*512+x]&0xfff];h*=1099511628211ull;}for(auto w:m.ram){h^=w;h*=1099511628211ull;}}

 printf("frames %d size %dx%d pc %08x hash %016llx audio %zu\n",n,m.frame.width,m.frame.height,m.cpu.m_pc,(unsigned long long)h,m.snd.out.size()/2);
 if(getenv("TRACE")){FILE*o=fopen(getenv("TRACE"),"w");for(size_t i=0;i<g_trace.size();i++)if(g_trace[i])fprintf(o,"%08x\n",unsigned(0xff800000u+i*16));fclose(o);}
 if(getenv("WAV")){std::ofstream o(getenv("WAV"),std::ios::binary);o.write((char*)m.snd.out.data(),m.snd.out.size()*4);}
}
