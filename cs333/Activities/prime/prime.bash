#!/bin/bash
#Ryan Sharma & Hector Ojeda M
LL=2
UL=$1

if [ -z "$UL" ]
then
	#echo "$UL"
	UL=100
fi

if [ 2 -le $UL ]
then
	echo "2"
fi

seq 3 2 ${UL} | factor $VAL | awk 'NF == 2 { print $2 }'

