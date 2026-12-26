cd @T2@; O=@DEV@/o; mkdir -p $O; F="-O2 -g1 -fPIC -fno-strict-aliasing -fwrapv -Isrc/core -Itools -Ithird_party/ymfm -Ithird_party/miniz -w"
[ -d third_party/mz ] && mv third_party/mz third_party/miniz
for f in third_party/miniz/miniz*.c; do o=$O/$(basename $f .c).o; [ $o -nt $f ] || gcc $F -c $f -o $o; done
for f in src/core/{m6809,soundboard,yunit,romset,tms34010,recomp_stub,recomp_runtime}.cpp third_party/ymfm/ymfm_opm.cpp tools/headless.cpp tools/t2recomp.cpp @DEV@/trace.cpp; do o=$O/$(basename $f .cpp).o; [ $o -nt $f -a $o -nt src/core/yunit.hpp -a $o -nt src/core/soundboard.hpp -a $o -nt src/core/recomp_ops.hpp ] || g++ -std=c++20 $F -c $f -o $o || exit 1; done
C="$O/miniz.o $O/miniz_tdef.o $O/miniz_tinfl.o $O/miniz_zip.o $O/m6809.o $O/soundboard.o $O/yunit.o $O/romset.o $O/tms34010.o $O/ymfm_opm.o"
g++ $C $O/headless.o $O/trace.o -o @DEV@/hl_trace
g++ $C $O/t2recomp.o $O/recomp_stub.o -o @DEV@/t2recomp
g++ -std=c++20 $F @DEV@/capi.cpp @DEV@/pr.cpp $C $O/trace.o -shared -o @DEV@/libt2core.so
