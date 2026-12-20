set pagination off
set $n = 0
break 25
command 1
silent
set $n = $n + 1
if $n >= 28 && $n <= 35
printf "@@@ %d %d %d %d\n", start, stop, step, i
end
continue
end
run -100 100 3 > /dev/null
quit
