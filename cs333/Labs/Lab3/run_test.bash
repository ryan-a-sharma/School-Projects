#!/bin/bash
#Ryan Sharma

END=10
END_USED=0
BEG=1
BEG_USED=0
VERBOSE=0

function show_help()
{
	echo "./run_test.bash [-h] [-b <begin>] [-e <end>] [-v]"
	echo "Today's date is " $(date)
}

while getopts "he:b:v" opt
do
	case $opt in
		h)
			show_help
			exit 0
			;;
		e)
			if [ ${OPTARG} -ge 1 ]
			then
				END=${OPTARG}
			fi
			END_USED=1
			;;
		b)
			if [ ${OPTARG} -ge 1 ]
			then
				BEG=${OPTARG}
			fi
			BEG_USED=1
			;;
		v)
			VERBOSE=1
			;;
		\?)
			exit 0
			;;
	esac
done

if [ ${BEG} -gt ${END} -o ${BEG_USED} -eq 0 -a ${END_USED} -eq 0 ]
then
	show_help
	exit 0
fi


if [ ${END} -gt 11 ]
then
	END=11
fi

for (( VAL=$BEG; VAL<=$END; VAL++ ))
do

	timeout -k 7s 5s ./foo $VAL

	if [ $? -eq 0 ]
	then
		echo $VAL " was successful"

	
	elif [ $VERBOSE -gt 0 ]
	then
		echo $VAL " returned " $?
	fi	
done
