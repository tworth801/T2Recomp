#include "@T2@/src/core/yunit.hpp"
#include <cstdio>
#include <algorithm>
extern "C" void* t2_gfx(YUnit*m){return m->gfx.data();}
extern "C" int t2_blits(YUnit*m,int32_t*o,int n){int k=0;for(auto&b:m->frame.blits){if(k/9>=n)break;o[k++]=b.gfx;o[k++]=b.x;o[k++]=b.y;o[k++]=b.w;o[k++]=b.h;o[k++]=b.rowbytes;o[k++]=b.pal;o[k++]=b.color;o[k++]=b.cmd;}return k/9;}
