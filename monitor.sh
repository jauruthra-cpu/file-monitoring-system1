#!/bin/bash
p="monitor1"
log="process.log"
prbs="segmentation fault|killed|core dumped"
echo "Monitoring started....." >> $log
while true
do
    if ! pgrep "$p" > /dev/null
    then
        echo "process is not running........" >> $log
    fi
    logs=$(dmesg | tail -n 50)
    echo "$logs" | grep -Ei "$prbs" | while read line
    do
        echo "processes crashed: $line" >> $log
    done
    sleep 5
done
