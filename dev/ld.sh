./t2recomp roms -d $1 $2 | paste -sd'|' | sed 's/|/\n/g' | awk '{printf "%s;  ", $0; if(NR%3==0)print ""}'
