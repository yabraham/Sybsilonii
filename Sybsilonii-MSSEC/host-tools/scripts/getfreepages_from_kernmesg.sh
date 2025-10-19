fgrep is_free= | fgrep -v is_free=0 | cut -d, -f6 | cut -d= -f2 | cut -d\) -f1 | awk '{ print 2^$1 }' | awk '{ nr=nr+$1;} END { print "Total number of pages is " nr ".\nTotal bytes is " nr * 4096 ". "; }'

