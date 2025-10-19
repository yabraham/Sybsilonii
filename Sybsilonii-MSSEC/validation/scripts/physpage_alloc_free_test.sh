alloc_cpu0=0
alloc_cpu1=0
alloc_cpu2=0
alloc_cpu3=0
alloc_cpu4=0
alloc_cpu5=0
alloc_cpu6=0
alloc_cpu7=0
alloc_cpu8=0
alloc_cpu9=0
alloc_cpu10=0
alloc_cpu11=0
alloc_cpu12=0
alloc_cpu13=0
alloc_cpu14=0
alloc_cpu15=0

alloc_fail_cpu0=0
alloc_fail_cpu1=0
alloc_fail_cpu2=0
alloc_fail_cpu3=0
alloc_fail_cpu4=0
alloc_fail_cpu5=0
alloc_fail_cpu6=0
alloc_fail_cpu7=0
alloc_fail_cpu8=0
alloc_fail_cpu9=0
alloc_fail_cpu10=0
alloc_fail_cpu11=0
alloc_fail_cpu12=0
alloc_fail_cpu13=0
alloc_fail_cpu14=0
alloc_fail_cpu15=0

alloc_try1_cpu0=0
alloc_try1_cpu1=0
alloc_try1_cpu2=0
alloc_try1_cpu3=0
alloc_try1_cpu4=0
alloc_try1_cpu5=0
alloc_try1_cpu6=0
alloc_try1_cpu7=0
alloc_try1_cpu8=0
alloc_try1_cpu9=0
alloc_try1_cpu10=0
alloc_try1_cpu11=0
alloc_try1_cpu12=0
alloc_try1_cpu13=0
alloc_try1_cpu14=0
alloc_try1_cpu15=0

alloc_try2_cpu0=0
alloc_try2_cpu1=0
alloc_try2_cpu2=0
alloc_try2_cpu3=0
alloc_try2_cpu4=0
alloc_try2_cpu5=0
alloc_try2_cpu6=0
alloc_try2_cpu7=0
alloc_try2_cpu8=0
alloc_try2_cpu9=0
alloc_try2_cpu10=0
alloc_try2_cpu11=0
alloc_try2_cpu12=0
alloc_try2_cpu13=0
alloc_try2_cpu14=0
alloc_try2_cpu15=0

alloc_try3_cpu0=0
alloc_try3_cpu1=0
alloc_try3_cpu2=0
alloc_try3_cpu3=0
alloc_try3_cpu4=0
alloc_try3_cpu5=0
alloc_try3_cpu6=0
alloc_try3_cpu7=0
alloc_try3_cpu8=0
alloc_try3_cpu9=0
alloc_try3_cpu10=0
alloc_try3_cpu11=0
alloc_try3_cpu12=0
alloc_try3_cpu13=0
alloc_try3_cpu14=0
alloc_try3_cpu15=0

alloc_try4_cpu0=0
alloc_try4_cpu1=0
alloc_try4_cpu2=0
alloc_try4_cpu3=0
alloc_try4_cpu4=0
alloc_try4_cpu5=0
alloc_try4_cpu6=0
alloc_try4_cpu7=0
alloc_try4_cpu8=0
alloc_try4_cpu9=0
alloc_try4_cpu10=0
alloc_try4_cpu11=0
alloc_try4_cpu12=0
alloc_try4_cpu13=0
alloc_try4_cpu14=0
alloc_try4_cpu15=0

alloc_tryf_cpu0=0
alloc_tryf_cpu1=0
alloc_tryf_cpu2=0
alloc_tryf_cpu3=0
alloc_tryf_cpu4=0
alloc_tryf_cpu5=0
alloc_tryf_cpu6=0
alloc_tryf_cpu7=0
alloc_tryf_cpu8=0
alloc_tryf_cpu9=0
alloc_tryf_cpu10=0
alloc_tryf_cpu11=0
alloc_tryf_cpu12=0
alloc_tryf_cpu13=0
alloc_tryf_cpu14=0
alloc_tryf_cpu15=0

free_cpu0=0
free_cpu1=0
free_cpu2=0
free_cpu3=0
free_cpu4=0
free_cpu5=0
free_cpu6=0
free_cpu7=0
free_cpu8=0
free_cpu9=0
free_cpu10=0
free_cpu11=0
free_cpu12=0
free_cpu13=0
free_cpu14=0
free_cpu15=0

alloc_blk0=0
alloc_blk1=0
alloc_blk2=0
alloc_blk3=0
alloc_blk4=0
alloc_blk5=0
alloc_blk6=0
alloc_blk7=0
alloc_blk8=0
alloc_blk9=0
alloc_blk10=0
alloc_blk11=0
alloc_blk12=0
alloc_blk13=0

failed_alloc_blk0=0
failed_alloc_blk1=0
failed_alloc_blk2=0
failed_alloc_blk3=0
failed_alloc_blk4=0
failed_alloc_blk5=0
failed_alloc_blk6=0
failed_alloc_blk7=0
failed_alloc_blk8=0
failed_alloc_blk9=0
failed_alloc_blk10=0
failed_alloc_blk11=0
failed_alloc_blk12=0
failed_alloc_blk13=0

merge_blk0=0
merge_blk1=0
merge_blk2=0
merge_blk3=0
merge_blk4=0
merge_blk5=0
merge_blk6=0
merge_blk7=0
merge_blk8=0
merge_blk9=0
merge_blk10=0
merge_blk11=0
merge_blk12=0
merge_blk13=0

push_committed=0
pick_committed=0
remove_committed=0
snatched_pages=0

echo ----------------------------------------------------------------------------

ln -sf ../bootstrap/outc outc

while true; do

#cp ../bootstrap/outc outc

prev_alloc_cpu0=$alloc_cpu0
prev_alloc_cpu1=$alloc_cpu1
prev_alloc_cpu2=$alloc_cpu2
prev_alloc_cpu3=$alloc_cpu3
prev_alloc_cpu4=$alloc_cpu4
prev_alloc_cpu5=$alloc_cpu5
prev_alloc_cpu6=$alloc_cpu6
prev_alloc_cpu7=$alloc_cpu7
prev_alloc_cpu8=$alloc_cpu8
prev_alloc_cpu9=$alloc_cpu9
prev_alloc_cpu10=$alloc_cpu10
prev_alloc_cpu11=$alloc_cpu11
prev_alloc_cpu12=$alloc_cpu12
prev_alloc_cpu13=$alloc_cpu13
prev_alloc_cpu14=$alloc_cpu14
prev_alloc_cpu15=$alloc_cpu15

prev_free_cpu0=$free_cpu0
prev_free_cpu1=$free_cpu1
prev_free_cpu2=$free_cpu2
prev_free_cpu3=$free_cpu3
prev_free_cpu4=$free_cpu4
prev_free_cpu5=$free_cpu5
prev_free_cpu6=$free_cpu6
prev_free_cpu7=$free_cpu7
prev_free_cpu8=$free_cpu8
prev_free_cpu9=$free_cpu9
prev_free_cpu10=$free_cpu10
prev_free_cpu11=$free_cpu11
prev_free_cpu12=$free_cpu12
prev_free_cpu13=$free_cpu13
prev_free_cpu14=$free_cpu14
prev_free_cpu15=$free_cpu15

prev_alloc_blk0=$alloc_blk0
prev_alloc_blk1=$alloc_blk1
prev_alloc_blk2=$alloc_blk2
prev_alloc_blk3=$alloc_blk3
prev_alloc_blk4=$alloc_blk4
prev_alloc_blk5=$alloc_blk5
prev_alloc_blk6=$alloc_blk6
prev_alloc_blk7=$alloc_blk7
prev_alloc_blk8=$alloc_blk8
prev_alloc_blk9=$alloc_blk9
prev_alloc_blk10=$alloc_blk10
prev_alloc_blk11=$alloc_blk11
prev_alloc_blk12=$alloc_blk12
prev_alloc_blk13=$alloc_blk13

prev_failed_alloc_blk0=$failed_alloc_blk0
prev_failed_alloc_blk1=$failed_alloc_blk1
prev_failed_alloc_blk2=$failed_alloc_blk2
prev_failed_alloc_blk3=$failed_alloc_blk3
prev_failed_alloc_blk4=$failed_alloc_blk4
prev_failed_alloc_blk5=$failed_alloc_blk5
prev_failed_alloc_blk6=$failed_alloc_blk6
prev_failed_alloc_blk7=$failed_alloc_blk7
prev_failed_alloc_blk8=$failed_alloc_blk8
prev_failed_alloc_blk9=$failed_alloc_blk9
prev_failed_alloc_blk10=$failed_alloc_blk10
prev_failed_alloc_blk11=$failed_alloc_blk11
prev_failed_alloc_blk12=$failed_alloc_blk12
prev_failed_alloc_blk13=$failed_alloc_blk13

prev_merge_blk0=$merge_blk0
prev_merge_blk1=$merge_blk1
prev_merge_blk2=$merge_blk2
prev_merge_blk3=$merge_blk3
prev_merge_blk4=$merge_blk4
prev_merge_blk5=$merge_blk5
prev_merge_blk6=$merge_blk6
prev_merge_blk7=$merge_blk7
prev_merge_blk8=$merge_blk8
prev_merge_blk9=$merge_blk9
prev_merge_blk10=$merge_blk10
prev_merge_blk11=$merge_blk11
prev_merge_blk12=$merge_blk12
prev_merge_blk13=$merge_blk13

prev_push_committed=$push_committed
prev_pick_committed=$pick_committed
prev_remove_committed=$remove_committed
prev_snatched_pages=$snatched_pages

alloc_cpu0=`(fgrep -a 'c0:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu1=`(fgrep -a 'c1:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu2=`(fgrep -a 'c2:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu3=`(fgrep -a 'c3:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu4=`(fgrep -a 'c4:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu5=`(fgrep -a 'c5:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu6=`(fgrep -a 'c6:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu7=`(fgrep -a 'c7:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu8=`(fgrep -a 'c8:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu9=`(fgrep -a 'c9:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu10=`(fgrep -a 'c10:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu11=`(fgrep -a 'c11:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu12=`(fgrep -a 'c12:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu13=`(fgrep -a 'c13:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu14=`(fgrep -a 'c14:a' outc 2>/dev/null | wc -l; ) &`
alloc_cpu15=`(fgrep -a 'c15:a' outc 2>/dev/null | wc -l; ) &`

alloc_try1_cpu0=`(egrep -a 'c0:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu1=`(egrep -a 'c1:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu2=`(egrep -a 'c2:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu3=`(egrep -a 'c3:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu4=`(egrep -a 'c4:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu5=`(egrep -a 'c5:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu6=`(egrep -a 'c6:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu7=`(egrep -a 'c7:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu8=`(egrep -a 'c8:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu9=`(egrep -a 'c9:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu10=`(egrep -a 'c10:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu11=`(egrep -a 'c11:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu12=`(egrep -a 'c12:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu13=`(egrep -a 'c13:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu14=`(egrep -a 'c14:t1:' outc 2>/dev/null | wc -l; ) &`
alloc_try1_cpu15=`(egrep -a 'c15:t1:' outc 2>/dev/null | wc -l; ) &`

alloc_try2_cpu0=`(egrep -a 'c0:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu1=`(egrep -a 'c1:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu2=`(egrep -a 'c2:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu3=`(egrep -a 'c3:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu4=`(egrep -a 'c4:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu5=`(egrep -a 'c5:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu6=`(egrep -a 'c6:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu7=`(egrep -a 'c7:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu8=`(egrep -a 'c8:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu9=`(egrep -a 'c9:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu10=`(egrep -a 'c10:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu11=`(egrep -a 'c11:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu12=`(egrep -a 'c12:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu13=`(egrep -a 'c13:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu14=`(egrep -a 'c14:t2:' outc 2>/dev/null | wc -l; ) &`
alloc_try2_cpu15=`(egrep -a 'c15:t2:' outc 2>/dev/null | wc -l; ) &`

alloc_try3_cpu0=`(egrep -a 'c0:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu1=`(egrep -a 'c1:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu2=`(egrep -a 'c2:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu3=`(egrep -a 'c3:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu4=`(egrep -a 'c4:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu5=`(egrep -a 'c5:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu6=`(egrep -a 'c6:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu7=`(egrep -a 'c7:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu8=`(egrep -a 'c8:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu9=`(egrep -a 'c9:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu10=`(egrep -a 'c10:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu11=`(egrep -a 'c11:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu12=`(egrep -a 'c12:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu13=`(egrep -a 'c13:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu14=`(egrep -a 'c14:t3:' outc 2>/dev/null | wc -l; ) &`
alloc_try3_cpu15=`(egrep -a 'c15:t3:' outc 2>/dev/null | wc -l; ) &`

alloc_try4_cpu0=`(egrep -a 'c0:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu1=`(egrep -a 'c1:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu2=`(egrep -a 'c2:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu3=`(egrep -a 'c3:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu4=`(egrep -a 'c4:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu5=`(egrep -a 'c5:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu6=`(egrep -a 'c6:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu7=`(egrep -a 'c7:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu8=`(egrep -a 'c8:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu9=`(egrep -a 'c9:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu10=`(egrep -a 'c10:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu11=`(egrep -a 'c11:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu12=`(egrep -a 'c12:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu13=`(egrep -a 'c13:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu14=`(egrep -a 'c14:t4:' outc 2>/dev/null | wc -l; ) &`
alloc_try4_cpu15=`(egrep -a 'c15:t4:' outc 2>/dev/null | wc -l; ) &`

alloc_tryf_cpu0=`(egrep -a 'c0:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu1=`(egrep -a 'c1:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu2=`(egrep -a 'c2:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu3=`(egrep -a 'c3:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu4=`(egrep -a 'c4:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu5=`(egrep -a 'c5:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu6=`(egrep -a 'c6:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu7=`(egrep -a 'c7:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu8=`(egrep -a 'c8:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu9=`(egrep -a 'c9:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu10=`(egrep -a 'c10:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu11=`(egrep -a 'c11:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu12=`(egrep -a 'c12:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu13=`(egrep -a 'c13:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu14=`(egrep -a 'c14:tf:' outc 2>/dev/null | wc -l; ) &`
alloc_tryf_cpu15=`(egrep -a 'c15:tf:' outc 2>/dev/null | wc -l; ) &`

alloc_fail_cpu0=`(fgrep -a 'c0:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu1=`(fgrep -a 'c1:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu2=`(fgrep -a 'c2:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu3=`(fgrep -a 'c3:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu4=`(fgrep -a 'c4:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu5=`(fgrep -a 'c5:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu6=`(fgrep -a 'c6:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu7=`(fgrep -a 'c7:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu8=`(fgrep -a 'c8:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu9=`(fgrep -a 'c9:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu10=`(fgrep -a 'c10:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu11=`(fgrep -a 'c11:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu12=`(fgrep -a 'c12:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu13=`(fgrep -a 'c13:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu14=`(fgrep -a 'c14:x:' outc 2>/dev/null | wc -l; ) &`
alloc_fail_cpu15=`(fgrep -a 'c15:x:' outc 2>/dev/null | wc -l; ) &`

free_cpu0=`(fgrep -a 'c0:f' outc 2>/dev/null | wc -l; ) &`
free_cpu1=`(fgrep -a 'c1:f' outc 2>/dev/null | wc -l; ) &`
free_cpu2=`(fgrep -a 'c2:f' outc 2>/dev/null | wc -l; ) &`
free_cpu3=`(fgrep -a 'c3:f' outc 2>/dev/null | wc -l; ) &`
free_cpu4=`(fgrep -a 'c4:f' outc 2>/dev/null | wc -l; ) &`
free_cpu5=`(fgrep -a 'c5:f' outc 2>/dev/null | wc -l; ) &`
free_cpu6=`(fgrep -a 'c6:f' outc 2>/dev/null | wc -l; ) &`
free_cpu7=`(fgrep -a 'c7:f' outc 2>/dev/null | wc -l; ) &`
free_cpu8=`(fgrep -a 'c8:f' outc 2>/dev/null | wc -l; ) &`
free_cpu9=`(fgrep -a 'c9:f' outc 2>/dev/null | wc -l; ) &`
free_cpu10=`(fgrep -a 'c10:f' outc 2>/dev/null | wc -l; ) &`
free_cpu11=`(fgrep -a 'c11:f' outc 2>/dev/null | wc -l; ) &`
free_cpu12=`(fgrep -a 'c12:f' outc 2>/dev/null | wc -l; ) &`
free_cpu13=`(fgrep -a 'c13:f' outc 2>/dev/null | wc -l; ) &`
free_cpu14=`(fgrep -a 'c14:f' outc 2>/dev/null | wc -l; ) &`
free_cpu15=`(fgrep -a 'c15:f' outc 2>/dev/null | wc -l; ) &`

alloc_blk0=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#1.' outc 2>/dev/null | wc -l; ) &`
alloc_blk1=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#2.' outc 2>/dev/null | wc -l; ) &`
alloc_blk2=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#4.' outc 2>/dev/null | wc -l; ) &`
alloc_blk3=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#8.' outc 2>/dev/null | wc -l; ) &`
alloc_blk4=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#16.' outc 2>/dev/null | wc -l; ) &`
alloc_blk5=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#32.' outc 2>/dev/null | wc -l; ) &`
alloc_blk6=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#64.' outc 2>/dev/null | wc -l; ) &`
alloc_blk7=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#128.' outc 2>/dev/null | wc -l; ) &`
alloc_blk8=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#256.' outc 2>/dev/null | wc -l; ) &`
alloc_blk9=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#512.' outc 2>/dev/null | wc -l; ) &`
alloc_blk10=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#1024.' outc 2>/dev/null | wc -l; ) &`
alloc_blk11=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#2048.' outc 2>/dev/null | wc -l; ) &`
alloc_blk12=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#4096.' outc 2>/dev/null | wc -l; ) &`
alloc_blk13=`(egrep -a 'c[[:digit:]][[:digit:]]?:a[[:digit:]][[:digit:]]*#8192.' outc 2>/dev/null | wc -l; ) &`

failed_alloc_blk0=`(fgrep -a 'no more blklevel 0 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk1=`(fgrep -a 'no more blklevel 1 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk2=`(fgrep -a 'no more blklevel 2 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk3=`(fgrep -a 'no more blklevel 3 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk4=`(fgrep -a 'no more blklevel 4 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk5=`(fgrep -a 'no more blklevel 5 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk6=`(fgrep -a 'no more blklevel 6 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk7=`(fgrep -a 'no more blklevel 7 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk8=`(fgrep -a 'no more blklevel 8 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk9=`(fgrep -a 'no more blklevel 9 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk10=`(fgrep -a 'no more blklevel 10 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk11=`(fgrep -a 'no more blklevel 11 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk12=`(fgrep -a 'no more blklevel 12 ' outc 2>/dev/null | wc -l; ) &`
failed_alloc_blk13=`(fgrep -a 'no more blklevel 13 ' outc 2>/dev/null | wc -l; ) &`

merge_blk0=`(fgrep -a 'two level 0 ' outc 2>/dev/null | wc -l; ) &`
merge_blk1=`(fgrep -a 'two level 1 ' outc 2>/dev/null | wc -l; ) &`
merge_blk2=`(fgrep -a 'two level 2 ' outc 2>/dev/null | wc -l; ) &`
merge_blk3=`(fgrep -a 'two level 3 ' outc 2>/dev/null | wc -l; ) &`
merge_blk4=`(fgrep -a 'two level 4 ' outc 2>/dev/null | wc -l; ) &`
merge_blk5=`(fgrep -a 'two level 5 ' outc 2>/dev/null | wc -l; ) &`
merge_blk6=`(fgrep -a 'two level 6 ' outc 2>/dev/null | wc -l; ) &`
merge_blk7=`(fgrep -a 'two level 7 ' outc 2>/dev/null | wc -l; ) &`
merge_blk8=`(fgrep -a 'two level 8 ' outc 2>/dev/null | wc -l; ) &`
merge_blk9=`(fgrep -a 'two level 9 ' outc 2>/dev/null | wc -l; ) &`
merge_blk10=`(fgrep -a 'two level 10 ' outc 2>/dev/null | wc -l; ) &`
merge_blk11=`(fgrep -a 'two level 11 ' outc 2>/dev/null | wc -l; ) &`
merge_blk12=`(fgrep -a 'two level 12 ' outc 2>/dev/null | wc -l; ) &`
merge_blk13=`(fgrep -a 'two level 13 ' outc 2>/dev/null | wc -l; ) &`

push_committed=`(fgrep -a 'push' outc 2>/dev/null | wc -l; ) &`
pick_committed=`(fgrep -a 'pick' outc 2>/dev/null | wc -l; ) &`
remove_committed=`(fgrep -a 'remove' outc 2>/dev/null | wc -l; ) &`
snatched_pages=`(fgrep -a 'snatched' outc 2>/dev/null | wc -l; ) &`

wait

delta_alloc_cpu0=$(($alloc_cpu0 - $prev_alloc_cpu0))
delta_alloc_cpu1=$(($alloc_cpu1 - $prev_alloc_cpu1))
delta_alloc_cpu2=$(($alloc_cpu2 - $prev_alloc_cpu2))
delta_alloc_cpu3=$(($alloc_cpu3 - $prev_alloc_cpu3))
delta_alloc_cpu4=$(($alloc_cpu4 - $prev_alloc_cpu4))
delta_alloc_cpu5=$(($alloc_cpu5 - $prev_alloc_cpu5))
delta_alloc_cpu6=$(($alloc_cpu6 - $prev_alloc_cpu6))
delta_alloc_cpu7=$(($alloc_cpu7 - $prev_alloc_cpu7))
delta_alloc_cpu8=$(($alloc_cpu8 - $prev_alloc_cpu8))
delta_alloc_cpu9=$(($alloc_cpu9 - $prev_alloc_cpu9))
delta_alloc_cpu10=$(($alloc_cpu10 - $prev_alloc_cpu10))
delta_alloc_cpu11=$(($alloc_cpu11 - $prev_alloc_cpu11))
delta_alloc_cpu12=$(($alloc_cpu12 - $prev_alloc_cpu12))
delta_alloc_cpu13=$(($alloc_cpu13 - $prev_alloc_cpu13))
delta_alloc_cpu14=$(($alloc_cpu14 - $prev_alloc_cpu14))
delta_alloc_cpu15=$(($alloc_cpu15 - $prev_alloc_cpu15))

total_alloc=$(($alloc_cpu0 + $alloc_cpu1 + $alloc_cpu2 + $alloc_cpu3	+		\
				$alloc_cpu4 + $alloc_cpu5 + $alloc_cpu6 + $alloc_cpu7 +			\
				$alloc_cpu8 + $alloc_cpu9 + $alloc_cpu10 + $alloc_cpu11 +		\
				$alloc_cpu12 + $alloc_cpu13 + $alloc_cpu14 + $alloc_cpu15))

total_try1_alloc=$(($alloc_try1_cpu0 + $alloc_try1_cpu1 + $alloc_try1_cpu2 + $alloc_try1_cpu3	+		\
				$alloc_try1_cpu4 + $alloc_try1_cpu5 + $alloc_try1_cpu6 + $alloc_try1_cpu7 +				\
				$alloc_try1_cpu8 + $alloc_try1_cpu9 + $alloc_try1_cpu10 + $alloc_try1_cpu11 +				\
				$alloc_try1_cpu12 + $alloc_try1_cpu13 + $alloc_try1_cpu14 + $alloc_try1_cpu15))

total_try2_alloc=$(($alloc_try2_cpu0 + $alloc_try2_cpu1 + $alloc_try2_cpu2 + $alloc_try2_cpu3	+		\
				$alloc_try2_cpu4 + $alloc_try2_cpu5 + $alloc_try2_cpu6 + $alloc_try2_cpu7 +				\
				$alloc_try2_cpu8 + $alloc_try2_cpu9 + $alloc_try2_cpu10 + $alloc_try2_cpu11 +				\
				$alloc_try2_cpu12 + $alloc_try2_cpu13 + $alloc_try2_cpu14 + $alloc_try2_cpu15))

total_try3_alloc=$(($alloc_try3_cpu0 + $alloc_try3_cpu1 + $alloc_try3_cpu2 + $alloc_try3_cpu3	+		\
				$alloc_try3_cpu4 + $alloc_try3_cpu5 + $alloc_try3_cpu6 + $alloc_try3_cpu7 +				\
				$alloc_try3_cpu8 + $alloc_try3_cpu9 + $alloc_try3_cpu10 + $alloc_try3_cpu11 +				\
				$alloc_try3_cpu12 + $alloc_try3_cpu13 + $alloc_try3_cpu14 + $alloc_try3_cpu15))

total_try4_alloc=$(($alloc_try4_cpu0 + $alloc_try4_cpu1 + $alloc_try4_cpu2 + $alloc_try4_cpu3	+		\
				$alloc_try4_cpu4 + $alloc_try4_cpu5 + $alloc_try4_cpu6 + $alloc_try4_cpu7 +				\
				$alloc_try4_cpu8 + $alloc_try4_cpu9 + $alloc_try4_cpu10 + $alloc_try4_cpu11 +				\
				$alloc_try4_cpu12 + $alloc_try4_cpu13 + $alloc_try4_cpu14 + $alloc_try4_cpu15))

total_tryf_alloc=$(($alloc_tryf_cpu0 + $alloc_tryf_cpu1 + $alloc_tryf_cpu2 + $alloc_tryf_cpu3	+		\
				$alloc_tryf_cpu4 + $alloc_tryf_cpu5 + $alloc_tryf_cpu6 + $alloc_tryf_cpu7 +				\
				$alloc_tryf_cpu8 + $alloc_tryf_cpu9 + $alloc_tryf_cpu10 + $alloc_tryf_cpu11 +				\
				$alloc_tryf_cpu12 + $alloc_tryf_cpu13 + $alloc_tryf_cpu14 + $alloc_tryf_cpu15))

delta_free_cpu0=$(($free_cpu0 - $prev_free_cpu0))
delta_free_cpu1=$(($free_cpu1 - $prev_free_cpu1))
delta_free_cpu2=$(($free_cpu2 - $prev_free_cpu2))
delta_free_cpu3=$(($free_cpu3 - $prev_free_cpu3))
delta_free_cpu4=$(($free_cpu4 - $prev_free_cpu4))
delta_free_cpu5=$(($free_cpu5 - $prev_free_cpu5))
delta_free_cpu6=$(($free_cpu6 - $prev_free_cpu6))
delta_free_cpu7=$(($free_cpu7 - $prev_free_cpu7))
delta_free_cpu8=$(($free_cpu8 - $prev_free_cpu8))
delta_free_cpu9=$(($free_cpu9 - $prev_free_cpu9))
delta_free_cpu10=$(($free_cpu10 - $prev_free_cpu10))
delta_free_cpu11=$(($free_cpu11 - $prev_free_cpu11))
delta_free_cpu12=$(($free_cpu12 - $prev_free_cpu12))
delta_free_cpu13=$(($free_cpu13 - $prev_free_cpu13))
delta_free_cpu14=$(($free_cpu14 - $prev_free_cpu14))
delta_free_cpu15=$(($free_cpu15 - $prev_free_cpu15))

total_free=$(($free_cpu0 + $free_cpu1 + $free_cpu2 + $free_cpu3	+		\
				$free_cpu4 + $free_cpu5 + $free_cpu6 + $free_cpu7 +			\
				$free_cpu8 + $free_cpu9 + $free_cpu10 + $free_cpu11 +		\
				$free_cpu12 + $free_cpu13 + $free_cpu14 + $free_cpu15))

total_alloc_delta=$(($delta_alloc_cpu0 + $delta_alloc_cpu1 + $delta_alloc_cpu2 + $delta_alloc_cpu3	+		\
				$delta_alloc_cpu4 + $delta_alloc_cpu5 + $delta_alloc_cpu6 + $delta_alloc_cpu7 +			\
				$delta_alloc_cpu8 + $delta_alloc_cpu9 + $delta_alloc_cpu10 + $delta_alloc_cpu11 +		\
				$delta_alloc_cpu12 + $delta_alloc_cpu13 + $delta_alloc_cpu14 + $delta_alloc_cpu15))

total_free_delta=$(($delta_free_cpu0 + $delta_free_cpu1 + $delta_free_cpu2 + $delta_free_cpu3	+		\
				$delta_free_cpu4 + $delta_free_cpu5 + $delta_free_cpu6 + $delta_free_cpu7 +			\
				$delta_free_cpu8 + $delta_free_cpu9 + $delta_free_cpu10 + $delta_free_cpu11 +		\
				$delta_free_cpu12 + $delta_free_cpu13 + $delta_free_cpu14 + $delta_free_cpu15))

echo "  cpu0: allocated: $alloc_cpu0, delta: +$(($alloc_cpu0 - $prev_alloc_cpu0)) | failed: $alloc_fail_cpu0 | try1: $alloc_try1_cpu0, try2: $alloc_try2_cpu0, try3: $alloc_try3_cpu0, try4: $alloc_try4_cpu0, tryf: $alloc_tryf_cpu0 | free: $free_cpu0, delta: $(($free_cpu0 - $prev_free_cpu0)) | diff: $(($alloc_cpu0 - $free_cpu0))"
echo "  cpu1: allocated: $alloc_cpu1, delta: +$(($alloc_cpu1 - $prev_alloc_cpu1)) | failed: $alloc_fail_cpu1 | try1: $alloc_try1_cpu1, try2: $alloc_try2_cpu1, try3: $alloc_try3_cpu1, try4: $alloc_try4_cpu1, tryf: $alloc_tryf_cpu1 | free: $free_cpu1, delta: $(($free_cpu1 - $prev_free_cpu1)) | diff: $(($alloc_cpu1 - $free_cpu1))"
echo "  cpu2: allocated: $alloc_cpu2, delta: +$(($alloc_cpu2 - $prev_alloc_cpu2)) | failed: $alloc_fail_cpu2 | try1: $alloc_try1_cpu2, try2: $alloc_try2_cpu2, try3: $alloc_try3_cpu2, try4: $alloc_try4_cpu2, tryf: $alloc_tryf_cpu2 | free: $free_cpu2, delta: $(($free_cpu2 - $prev_free_cpu2)) | diff: $(($alloc_cpu2 - $free_cpu2))"
echo "  cpu3: allocated: $alloc_cpu3, delta: +$(($alloc_cpu3 - $prev_alloc_cpu3)) | failed: $alloc_fail_cpu3 | try1: $alloc_try1_cpu3, try2: $alloc_try2_cpu3, try3: $alloc_try3_cpu3, try4: $alloc_try4_cpu3, tryf: $alloc_tryf_cpu3 | free: $free_cpu3, delta: $(($free_cpu3 - $prev_free_cpu3)) | diff: $(($alloc_cpu3 - $free_cpu3))"
echo "  cpu4: allocated: $alloc_cpu4, delta: +$(($alloc_cpu4 - $prev_alloc_cpu4)) | failed: $alloc_fail_cpu4 | try1: $alloc_try1_cpu4, try2: $alloc_try2_cpu4, try3: $alloc_try3_cpu4, try4: $alloc_try4_cpu4, tryf: $alloc_tryf_cpu4 | free: $free_cpu4, delta: $(($free_cpu4 - $prev_free_cpu4)) | diff: $(($alloc_cpu4 - $free_cpu4))"
echo "  cpu5: allocated: $alloc_cpu5, delta: +$(($alloc_cpu5 - $prev_alloc_cpu5)) | failed: $alloc_fail_cpu5 | try1: $alloc_try1_cpu5, try2: $alloc_try2_cpu5, try3: $alloc_try3_cpu5, try4: $alloc_try4_cpu5, tryf: $alloc_tryf_cpu5 | free: $free_cpu5, delta: $(($free_cpu5 - $prev_free_cpu5)) | diff: $(($alloc_cpu5 - $free_cpu5))"
echo "  cpu6: allocated: $alloc_cpu6, delta: +$(($alloc_cpu6 - $prev_alloc_cpu6)) | failed: $alloc_fail_cpu6 | try1: $alloc_try1_cpu6, try2: $alloc_try2_cpu6, try3: $alloc_try3_cpu6, try4: $alloc_try4_cpu6, tryf: $alloc_tryf_cpu6 | free: $free_cpu6, delta: $(($free_cpu6 - $prev_free_cpu6)) | diff: $(($alloc_cpu6 - $free_cpu6))"
echo "  cpu7: allocated: $alloc_cpu7, delta: +$(($alloc_cpu7 - $prev_alloc_cpu7)) | failed: $alloc_fail_cpu7 | try1: $alloc_try1_cpu7, try2: $alloc_try2_cpu7, try3: $alloc_try3_cpu7, try4: $alloc_try4_cpu7, tryf: $alloc_tryf_cpu7 | free: $free_cpu7, delta: $(($free_cpu7 - $prev_free_cpu7)) | diff: $(($alloc_cpu7 - $free_cpu7))"
echo "  cpu8: allocated: $alloc_cpu8, delta: +$(($alloc_cpu8 - $prev_alloc_cpu8)) | failed: $alloc_fail_cpu8 | try1: $alloc_try1_cpu8, try2: $alloc_try2_cpu8, try3: $alloc_try3_cpu8, try4: $alloc_try4_cpu8, tryf: $alloc_tryf_cpu8 | free: $free_cpu8, delta: $(($free_cpu8 - $prev_free_cpu8)) | diff: $(($alloc_cpu8 - $free_cpu8))"
echo "  cpu9: allocated: $alloc_cpu9, delta: +$(($alloc_cpu9 - $prev_alloc_cpu9)) | failed: $alloc_fail_cpu9 | try1: $alloc_try1_cpu9, try2: $alloc_try2_cpu9, try3: $alloc_try3_cpu9, try4: $alloc_try4_cpu9, tryf: $alloc_tryf_cpu9 | free: $free_cpu9, delta: $(($free_cpu9 - $prev_free_cpu9)) | diff: $(($alloc_cpu9 - $free_cpu9))"
echo " cpu10: allocated: $alloc_cpu10, delta: +$(($alloc_cpu10 - $prev_alloc_cpu10)) | failed: $alloc_fail_cpu10 | try1: $alloc_try1_cpu10, try2: $alloc_try2_cpu10, try3: $alloc_try3_cpu10, try4: $alloc_try4_cpu10, tryf: $alloc_tryf_cpu10 | free: $free_cpu10, delta: $(($free_cpu10 - $prev_free_cpu10)) | diff: $(($alloc_cpu10 - $free_cpu10))"
echo " cpu11: allocated: $alloc_cpu11, delta: +$(($alloc_cpu11 - $prev_alloc_cpu11)) | failed: $alloc_fail_cpu11 | try1: $alloc_try1_cpu11, try2: $alloc_try2_cpu11, try3: $alloc_try3_cpu11, try4: $alloc_try4_cpu11, tryf: $alloc_tryf_cpu11 | free: $free_cpu11, delta: $(($free_cpu11 - $prev_free_cpu11)) | diff: $(($alloc_cpu11 - $free_cpu11))"
echo " cpu12: allocated: $alloc_cpu12, delta: +$(($alloc_cpu12 - $prev_alloc_cpu12)) | failed: $alloc_fail_cpu12 | try1: $alloc_try1_cpu12, try2: $alloc_try2_cpu12, try3: $alloc_try3_cpu12, try4: $alloc_try4_cpu12, tryf: $alloc_tryf_cpu12 | free: $free_cpu12, delta: $(($free_cpu12 - $prev_free_cpu12)) | diff: $(($alloc_cpu12 - $free_cpu12))"
echo " cpu13: allocated: $alloc_cpu13, delta: +$(($alloc_cpu13 - $prev_alloc_cpu13)) | failed: $alloc_fail_cpu13 | try1: $alloc_try1_cpu13, try2: $alloc_try2_cpu13, try3: $alloc_try3_cpu13, try4: $alloc_try4_cpu13, tryf: $alloc_tryf_cpu13 | free: $free_cpu13, delta: $(($free_cpu13 - $prev_free_cpu13)) | diff: $(($alloc_cpu13 - $free_cpu13))"
echo " cpu14: allocated: $alloc_cpu14, delta: +$(($alloc_cpu14 - $prev_alloc_cpu14)) | failed: $alloc_fail_cpu14 | try1: $alloc_try1_cpu14, try2: $alloc_try2_cpu14, try3: $alloc_try3_cpu14, try4: $alloc_try4_cpu14, tryf: $alloc_tryf_cpu14 | free: $free_cpu14, delta: $(($free_cpu14 - $prev_free_cpu14)) | diff: $(($alloc_cpu14 - $free_cpu14))"
echo " cpu15: allocated: $alloc_cpu15, delta: +$(($alloc_cpu15 - $prev_alloc_cpu15)) | failed: $alloc_fail_cpu15 | try1: $alloc_try1_cpu15, try2: $alloc_try2_cpu15, try3: $alloc_try3_cpu15, try4: $alloc_try4_cpu15, tryf: $alloc_tryf_cpu15 | free: $free_cpu15, delta: $(($free_cpu15 - $prev_free_cpu15)) | diff: $(($alloc_cpu15 - $free_cpu15))"

echo ----------------------------------------------------------------------------
echo "    blk0 allocated: $alloc_blk0, delta: +$(($alloc_blk0 - $prev_alloc_blk0)) | failed: $failed_alloc_blk0, delta: +$(($failed_alloc_blk0 - $prev_failed_alloc_blk0))"
echo "    blk1 allocated: $alloc_blk1, delta: +$(($alloc_blk1 - $prev_alloc_blk1)) | failed: $failed_alloc_blk1, delta: +$(($failed_alloc_blk1 - $prev_failed_alloc_blk1))"
echo "    blk2 allocated: $alloc_blk2, delta: +$(($alloc_blk2 - $prev_alloc_blk2)) | failed: $failed_alloc_blk2, delta: +$(($failed_alloc_blk2 - $prev_failed_alloc_blk2))"
echo "    blk4 allocated: $alloc_blk3, delta: +$(($alloc_blk3 - $prev_alloc_blk3)) | failed: $failed_alloc_blk3, delta: +$(($failed_alloc_blk3 - $prev_failed_alloc_blk3))"
echo "    blk8 allocated: $alloc_blk4, delta: +$(($alloc_blk4 - $prev_alloc_blk4)) | failed: $failed_alloc_blk4, delta: +$(($failed_alloc_blk4 - $prev_failed_alloc_blk4))"
echo "   blk16 allocated: $alloc_blk5, delta: +$(($alloc_blk5 - $prev_alloc_blk5)) | failed: $failed_alloc_blk5, delta: +$(($failed_alloc_blk5 - $prev_failed_alloc_blk5))"
echo "   blk32 allocated: $alloc_blk6, delta: +$(($alloc_blk6 - $prev_alloc_blk6)) | failed: $failed_alloc_blk6, delta: +$(($failed_alloc_blk6 - $prev_failed_alloc_blk6))"
echo "   blk64 allocated: $alloc_blk7, delta: +$(($alloc_blk7 - $prev_alloc_blk7)) | failed: $failed_alloc_blk7, delta: +$(($failed_alloc_blk7 - $prev_failed_alloc_blk7))"
echo "  blk128 allocated: $alloc_blk8, delta: +$(($alloc_blk8 - $prev_alloc_blk8)) | failed: $failed_alloc_blk8, delta: +$(($failed_alloc_blk8 - $prev_failed_alloc_blk8))"
echo "  blk256 allocated: $alloc_blk9, delta: +$(($alloc_blk9 - $prev_alloc_blk9)) | failed: $failed_alloc_blk9, delta: +$(($failed_alloc_blk9 - $prev_failed_alloc_blk9))"
echo "  blk512 allocated: $alloc_blk10, delta: +$(($alloc_blk10 - $prev_alloc_blk10)) | failed: $failed_alloc_blk10, delta: +$(($failed_alloc_blk10 - $prev_failed_alloc_blk10))"
echo " blk1024 allocated: $alloc_blk11, delta: +$(($alloc_blk11 - $prev_alloc_blk11)) | failed: $failed_alloc_blk11, delta: +$(($failed_alloc_blk11 - $prev_failed_alloc_blk11))"
echo " blk2048 allocated: $alloc_blk12, delta: +$(($alloc_blk12 - $prev_alloc_blk12)) | failed: $failed_alloc_blk12, delta: +$(($failed_alloc_blk12 - $prev_failed_alloc_blk12))"
echo " blk4192 allocated: $alloc_blk13, delta: +$(($alloc_blk13 - $prev_alloc_blk13)) | failed: $failed_alloc_blk13, delta: +$(($failed_alloc_blk13 - $prev_failed_alloc_blk13))"
echo ----------------------------------------------------------------------------
echo "    blk0 merged: $merge_blk0, delta: +$(($merge_blk0 - $prev_merge_blk0))"
echo "    blk1 merged: $merge_blk1, delta: +$(($merge_blk1 - $prev_merge_blk1))"
echo "    blk2 merged: $merge_blk2, delta: +$(($merge_blk2 - $prev_merge_blk2))"
echo "    blk4 merged: $merge_blk3, delta: +$(($merge_blk3 - $prev_merge_blk3))"
echo "    blk8 merged: $merge_blk4, delta: +$(($merge_blk4 - $prev_merge_blk4))"
echo "   blk16 merged: $merge_blk5, delta: +$(($merge_blk5 - $prev_merge_blk5))"
echo "   blk32 merged: $merge_blk6, delta: +$(($merge_blk6 - $prev_merge_blk6))"
echo "   blk64 merged: $merge_blk7, delta: +$(($merge_blk7 - $prev_merge_blk7))"
echo "  blk128 merged: $merge_blk8, delta: +$(($merge_blk8 - $prev_merge_blk8))"
echo "  blk256 merged: $merge_blk9, delta: +$(($merge_blk9 - $prev_merge_blk9))"
echo "  blk512 merged: $merge_blk10, delta: +$(($merge_blk10 - $prev_merge_blk10))"
echo " blk1024 merged: $merge_blk11, delta: +$(($merge_blk11 - $prev_merge_blk11))"
echo " blk2048 merged: $merge_blk12, delta: +$(($merge_blk12 - $prev_merge_blk12))"
echo " blk4192 merged: $merge_blk13, delta: +$(($merge_blk13 - $prev_merge_blk13))"
echo ----------------------------------------------------------------------------
echo "TOTAL: allocated: $total_alloc, delta: +$total_alloc_delta | free: $total_free, delta: $total_free_delta | diff: $(($total_alloc - $total_free))"
echo ----------------------------------------------------------------------------
echo "          pushed: $push_committed, delta: +$(($push_committed - $prev_push_committed))"
echo "          picked: $pick_committed, delta: +$(($pick_committed - $prev_pick_committed))"
echo "         removed: $remove_committed, delta: +$(($remove_committed - $prev_remove_committed))"
echo "        snatched: $snatched_pages, delta: +$(($snatched_pages - $prev_snatched_pages))"
echo ----------------------------------------------------------------------------
sleep .1
done
