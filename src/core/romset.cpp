// Loads the T2 LA4 set from a .zip or a folder and verifies every CRC.
#include "yunit.hpp"
#include "lang.hpp"
#include "miniz.h"
#include <filesystem>
#include <fstream>
namespace fs=std::filesystem;
namespace { struct Def{const char*chip;uint32_t size,crc;}; const Def defs[]={
 {"u105",0x80000,0xd4d8d884},{"u89",0x80000,0x25359415},
 {"u111",0x80000,0x916d0197},{"u112",0x80000,0x39ae1c87},{"u113",0x80000,0xcb5084e5},{"u114",0x80000,0x53c516ec},
 {"u95",0x80000,0xdd39cf73},{"u96",0x80000,0x31f4fd36},{"u97",0x80000,0x7f72e775},{"u98",0x80000,0x1a20ce29},
 {"u106",0x80000,0xf08a9536},{"u107",0x80000,0x268d4035},{"u108",0x80000,0x379fdaed},{"u109",0x80000,0x306a9366},
 {"u3",0x20000,0x73c3f5c4},{"u12",0x40000,0xe192a40d},{"u13",0x40000,0x956fa80b}}; }
RomSet load_romset(const std::string& path,std::string& err){
	std::vector<uint8_t> f[17]; RomSet r;
	auto take=[&](std::vector<uint8_t>&& d){uint32_t c=uint32_t(mz_crc32(0,d.data(),d.size()));for(int i=0;i<17;i++)if(defs[i].crc==c&&defs[i].size==d.size()){f[i]=std::move(d);return;}};
	const fs::path p=fs::u8path(path); std::error_code ec;
	if(fs::is_directory(p,ec)){ for(auto&e:fs::directory_iterator(p,ec)) if(e.is_regular_file()&&e.file_size()<=0x80000){std::ifstream s(e.path(),std::ios::binary);take({std::istreambuf_iterator<char>(s),{}});} }
	else { std::ifstream s(p,std::ios::binary); if(!s){err=t2::tr("ROM file not found: ","ROM-bestand niet gevonden: ")+path;return r;} std::vector<uint8_t> z{std::istreambuf_iterator<char>(s),{}};
		mz_zip_archive a{}; if(!mz_zip_reader_init_mem(&a,z.data(),z.size(),0)){err=t2::tr("Not a valid zip file: ","Geen geldig zip-bestand: ")+path;return r;}
		for(unsigned i=0;i<mz_zip_reader_get_num_files(&a);i++){mz_zip_archive_file_stat st;if(!mz_zip_reader_file_stat(&a,i,&st)||st.m_uncomp_size>0x80000)continue;std::vector<uint8_t> d(size_t(st.m_uncomp_size));if(mz_zip_reader_extract_to_mem(&a,i,d.data(),d.size(),0))take(std::move(d));} mz_zip_reader_end(&a); }
	for(int i=0;i<17;i++)if(f[i].empty())err+=(err.empty()?t2::tr("Missing or different ROM chips (LA4 needed): ","Ontbrekende of afwijkende ROM (LA4 vereist): "):", ")+std::string(defs[i].chip);
	if(!err.empty())return r;
	r.main.resize(0x100000);for(size_t i=0;i<0x80000;i++){r.main[i*2]=f[0][i];r.main[i*2+1]=f[1][i];}
	for(int i=2;i<14;i++)r.gfx.insert(r.gfx.end(),f[i].begin(),f[i].end());
	r.u3=std::move(f[14]);r.u12=std::move(f[15]);r.u13=std::move(f[16]);return r;
}
