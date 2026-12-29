set confirm off
set width 0
set style enabled off
break main
run
info source
next
next
info registers edi
stepi
backtrace
next
next
next
next
info registers eax edi
finish
info registers eax
next
next
info registers ebx
break by_hand.h:6
continue
info registers ebx
info source
next
next
info registers eax
list factorial
list by_hand.h:1,7
info line again
info symbol again
continue
