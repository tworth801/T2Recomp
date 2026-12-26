cd @T2@; O=@DEV@/o; F="-O2 -fno-strict-aliasing -fwrapv -Isrc/core -Ithird_party/ymfm -Ithird_party/miniz -w"
ls @DEV@/gen/*.cpp src/core/recomp_runtime.cpp | xargs -P2 -I{} sh -c 'g++ -std=c++20 '"$F"' -c {} -o '$O'/r_$(basename {} .cpp).o'
g++ $O/miniz.o $O/miniz_tdef.o $O/miniz_tinfl.o $O/miniz_zip.o $O/m6809.o $O/soundboard.o $O/yunit.o $O/romset.o $O/tms34010.o $O/ymfm_opm.o $O/headless.o $O/r_*.o -x c++ - -o @DEV@/hl_rec <<< '#include <vector>
std::vector<bool> g_trace;'
