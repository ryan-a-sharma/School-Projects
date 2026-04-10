#!/bin/bash
#Ryan Sharma, Hector Ojeda, Kayla Tran

echo "____ Process list ____"

for VAL in {1..3}
do
	find /proc -ignore_readdir_race -maxdepth 2 -user $LOGNAME -name status 2> /dev/null | cut -d '/' -f 3
	NUM_PROC="???"
	echo "____ total processes ${NUM_PROC} ____"
	echo""
	sleep 2s
done
