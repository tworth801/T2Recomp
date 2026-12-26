#!/usr/bin/env bash
# dev/setup.sh <map met uitgepakte ROM of term2.zip> [werkmap]
# Zet het testgereedschap klaar op Linux of WSL (g++ 13+, python3 met numpy en opencv-python). Raakt de broncode niet aan.
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd); ROM=$(realpath "$1"); W=${2:-$HOME/t2dev}; mkdir -p "$W/roms" "$W/run" "$W/gen" "$W/sc" "$W/o" "$W/o2" "$W/o3"
cp -r "$R"/dev/. "$W"/; if [ -d "$ROM" ]; then cp "$ROM"/* "$W/roms/"; else unzip -qo "$ROM" -d "$W/roms"; fi
grep -rlI '@T2@\|@DEV@' "$W" --include='*.sh' --include='*.py' --include='*.cpp' | grep -v '/setup.sh$' | xargs sed -i "s#@T2@#$R#g; s#@DEV@#$W#g"
cd "$W"; bash mk.sh; ./t2recomp roms "$R/tools/t2_la4.entries" gen; bash mkr.sh; bash mks.sh
echo "Klaar in $W. Voorbeeld: ./scan roms 3 3000 30 sc/L3 && python3 sht.py sc/L3 sc/blad.png 3 10 8 12"
