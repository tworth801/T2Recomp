// t2recomp <rom.zip|dir> <entries.txt> <out dir>
// Static recompiler: translates the TMS34010 program in the user's own ROM set to C++.
#include "yunit.hpp"
#include "optable.inc"
#include <set>
#include <fstream>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
static std::vector<uint16_t> R; static constexpr uint32_t Base=0xff800000u;
static bool inrom(uint32_t a){return a>=Base&&!(a&15);} static uint16_t W(uint32_t a){return R[(a-Base)>>4&0x7ffff];} static uint32_t L(uint32_t a){return W(a)|uint32_t(W(a+16))<<16;}
struct Ins{uint32_t pc,next,target=0;uint16_t op;const char*name;bool end=false,jump=false,call=false,cond=false;std::string cc;uint64_t imm=0;bool ok=true;};
static bool pre(const char*n,const char*p){return !strncmp(n,p,strlen(p));}
static Ins decode(uint32_t pc){
	Ins i;i.pc=pc;i.op=W(pc);auto&e=kOps[kOpIndex[i.op>>4]];i.name=e.name;std::string n=e.name;int words=e.words;uint32_t a=pc+16;
	if(n=="unimpl"||n=="illop"){i.ok=n=="unimpl"&&false;}
	if(pre(e.name,"j_")){ i.jump=true; i.cc=n.substr(2,n.rfind('_')-2); char k=n.back(); int lo=i.op&15;
		if(k=='0'&&!lo){words=1;i.target=a+16+uint32_t(int32_t(int16_t(W(a)))*16);} else if(k=='8'&&!lo){words=2;i.target=L(a)&~15u;} else i.target=a+uint32_t(int32_t(int8_t(i.op))*16);
		if(i.cc=="UC")i.end=true; else i.cond=true; }
	else if(n=="callr"){words=1;i.call=true;i.target=a+16+uint32_t(int32_t(int16_t(W(a)))*16);}
	else if(n=="calla"){words=2;i.call=true;i.target=L(a)&~15u;}
	else if(pre(e.name,"dsjs")){i.cond=true;int k=(i.op>>5)&31;i.target=(i.op&0x400)?a-uint32_t(k*16):a+uint32_t(k*16);}
	else if(pre(e.name,"dsj")){words=1;i.cond=true;i.target=a+16+uint32_t(int32_t(int16_t(W(a)))*16);}
	else if(pre(e.name,"jump")||n=="rets"||n=="reti"||pre(e.name,"exgpc")||n=="trap")i.end=true;
	i.next=a+uint32_t(words)*16; for(int w=0;w<words;w++)i.imm|=uint64_t(W(a+uint32_t(w)*16))<<(16*w);
	return i;
}
static bool stores(const std::string&n){ if(pre(n.c_str(),"move_rr")||pre(n.c_str(),"movi")||pre(n.c_str(),"movk")||pre(n.c_str(),"movx")||pre(n.c_str(),"movy"))return false;
	for(const char*p:{"move0_","move1_","movb_"})if(pre(n.c_str(),p)){auto t=n.substr(strlen(p));for(const char*l:{"nr_","dn_r_","ni_r_","no_r_","ar_"})if(pre(t.c_str(),l))return false;return true;}
	for(const char*p:{"pix","fill","line","drav","mmtm","call_","push","pop","putst","eint","dint","mmfm","unimpl","illop","setf"})if(pre(n.c_str(),p))return true; return false; }
int main(int c,char**v){
	if(c<4){puts("usage: t2recomp <rom.zip|dir> <entries.txt> <outdir>");return 1;} std::string err;auto rs=load_romset(v[1],err);if(!err.empty()){puts(err.c_str());return 1;}
	R.resize(0x80000);for(size_t i=0;i<R.size();i++)R[i]=uint16_t(rs.main[i*2]|rs.main[i*2+1]<<8);
	if(!strcmp(v[2],"-d")){ // linear listing: t2recomp rom -d start end
		uint32_t e=c>4?uint32_t(strtoul(v[4],nullptr,16)):0; for(uint32_t p=uint32_t(strtoul(v[3],nullptr,16));p<e;){Ins i=decode(p);printf("%08x %-14s %04x",p,i.name,i.op);if(i.target)printf(" -> %08x",i.target);else if(i.next>p+16)printf(" #%llx",(unsigned long long)i.imm);puts("");p=i.next;} return 0; }
	std::vector<uint32_t> work;std::set<uint32_t> lead;std::map<uint32_t,Ins> code;std::set<uint32_t> hard;
	auto add=[&](uint32_t a){if(inrom(a)&&lead.insert(a).second)work.push_back(a);};
	for(uint32_t a=0xfffffc00u;a;a+=32)if(uint32_t t=L(a);inrom(t))add(t);
	{std::ifstream f(v[2]);std::string l;while(std::getline(f,l))if(!l.empty()&&l[0]!='#'){uint32_t a=uint32_t(strtoul(l.c_str(),nullptr,16));hard.insert(a);add(a);}}
	auto drain=[&]{while(!work.empty()){uint32_t p=work.back();work.pop_back();
		while(inrom(p)&&!code.count(p)){Ins i=decode(p);if(!i.ok)break;code[p]=i;if(i.target)add(i.target);if(i.end)break;if(i.call||i.cond||i.next!=p+16*(1)*1&&false)add(i.next);p=i.next;}
		}};
	drain();
	// speculative: direct call sites and code pointers loaded as immediates anywhere in ROM, accepted only when they decode cleanly
	auto plausible=[&](uint32_t p){for(int n=0;n<400;n++){if(!inrom(p))return false;if(code.count(p))return true;Ins i=decode(p);if(!i.ok)return false;if(i.target&&!inrom(i.target))return false;if(i.end)return n>0;p=i.next;}return false;};
	for(int pass=0;pass<3;pass++){size_t b=code.size();for(uint32_t p=Base;p<0xffffff00u;p+=16){uint16_t o=W(p);if((o==0x0d5f||(o&0xffe0)==0x09e0)){uint32_t t=L(p+16);if(t>=0xffc00000u&&!(t&15)&&!code.count(t)&&code.count(p)&&plausible(t))add(t);}}drain();if(code.size()==b)break;}
	for(auto&[p,i]:code)if(i.call)lead.insert(i.next);
	std::filesystem::create_directories(v[3]); std::string out=v[3];
	std::vector<std::vector<Ins*>> regs; uint32_t exp=0; for(auto&[p,i]:code){ if(regs.empty()||p!=exp||(regs.back().size()>=350&&lead.count(p)))regs.emplace_back(); regs.back().push_back(&i); exp=i.next; }
	std::ofstream f; int nf=0; size_t inf=0; std::vector<std::string> tabs; size_t entries=0;
	auto open=[&]{ f.close(); char n[64]; snprintf(n,64,"/t2_code_%02d.cpp",nf++); f.open(out+n); f<<"// GENERATED from your own ROM set by t2recomp. Contains game code: do not redistribute.\n#include \"recomp_ops.hpp\"\n"; inf=0; };
	std::string ent; open(); char b[256];
	std::string decl,rows;
	for(auto&reg:regs){ if(inf>7000)open(); std::set<uint32_t> in;for(auto*i:reg)in.insert(i->pc); inf+=reg.size();
		std::set<uint32_t> lab;for(auto*i:reg)if(lead.count(i->pc)||i==reg[0])lab.insert(i->pc);
		snprintf(b,256,"void fn_%08x(RC& r)\n{\n\tswitch (r.m_pc) {\n",reg[0]->pc);f<<b; for(uint32_t l:lab){snprintf(b,256,"\tcase 0x%08xu: goto L_%08x;\n",l,l);f<<b;} f<<"\tdefault: return;\n\t}\n";
		snprintf(b,256,"void fn_%08x(RC&);\n",reg[0]->pc);decl+=b;for(uint32_t l:lab){snprintf(b,256,"{0x%08xu,fn_%08x},\n",l,reg[0]->pc);rows+=b;entries++;}
		auto go=[&](uint32_t t){char q[96];if(lab.count(t))snprintf(q,96,"goto L_%08x;",t);else snprintf(q,96,"{ r.m_pc = 0x%08xu; return; }",t);return std::string(q);};
		for(size_t k=0;k<reg.size();k++){Ins&i=*reg[k]; if(lab.count(i.pc)){snprintf(b,256,"L_%08x:\n",i.pc);f<<b;} std::string n=i.name;
			if(Tms34010::is_hook(i.pc)){snprintf(b,256,"\tHOOK(0x%08xu)\n",i.pc);f<<b;}
			if(i.jump){static const std::map<std::string,const char*> C={{"UC","1"},{"P","!cN && !cZ"},{"LS","cC || cZ"},{"HI","!cC && !cZ"},{"LT","cN != cV"},{"GE","cN == cV"},{"LE","cN != cV || cZ"},{"GT","cN == cV && !cZ"},{"C","cC"},{"NC","!cC"},{"EQ","cZ"},{"NE","!cZ"},{"V","cV"},{"NV","!cV"},{"N","cN"},{"NN","!cN"}};
				int words=int((i.next-i.pc)/16)-1; int tk=words?3:2,nt=words==2?4:words==1?2:1;
				snprintf(b,256,"\tif (%s) { r.m_icount -= %d; YIELD(0x%08xu) ",C.at(i.cc),tk,i.target);f<<b<<go(i.target);f<<" }";if(!i.end){snprintf(b,256," r.m_icount -= %d; YIELD(0x%08xu)",nt,i.next);f<<b;}f<<"\n";
			} else {
				const char*m=(i.end||i.call)?"J":(stores(n)||i.cond)?"S":"I";
				if(i.cond){snprintf(b,256,"\tr.m_pc = 0x%08xu; r.r_%s(0x%04x,0x%llxull); if (r.m_icount <= 0) return; if (r.m_pc != 0x%08xu) %s\n",i.pc+16,i.name,i.op,(unsigned long long)i.imm,i.next,go(i.target).c_str());f<<b;}
				else if(*m=='J'){snprintf(b,256,"\tJ(0x%08xu, %s, 0x%04x, 0x%llxull)",i.pc,i.name,i.op,(unsigned long long)i.imm);f<<b;if(i.call)f<<" "<<go(i.target);else f<<" return;";f<<"\n";}
				else{snprintf(b,256,"\t%s(0x%08xu, 0x%08xu, %s, 0x%04x, 0x%llxull)\n",m,i.pc,i.next,i.name,i.op,(unsigned long long)i.imm);f<<b;}
			}
			if(k+1==reg.size()&&!i.end&&!i.call){snprintf(b,256,"\tr.m_pc = 0x%08xu;\n",i.next);f<<b;}
			else if(i.call&&k+1<reg.size()){} }
		f<<"}\n"; }
	f.close(); f.open(out+"/t2_table.cpp"); f<<"// GENERATED\n#include \"recomp_ops.hpp\"\n"<<decl<<"extern const RecompEntry recomp_entries[] = {\n"<<rows<<"};\nextern const unsigned recomp_entry_count = "<<entries<<";\n"; f.close();
	printf("%zu instructions, %zu functions, %zu entry points, %d files\n",code.size(),regs.size(),entries,nf);
}
