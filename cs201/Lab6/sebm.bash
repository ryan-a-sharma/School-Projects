#!/bin/bash

SDIR=.
LAB=Lab6
JDIR=~rchaney/Classes/cs201/Labs/${LAB}

SEBM=sebm
SUCCESS=0
TOTAL_POINTS=2
OUT_OF=100
CLEANUP=1
#DIFF_OPTIONS="-B -w -i"
DIFF_OPTIONS=""
TIMEOUT=5

while getopts "xC" opt
do
    case $opt in
	    x)
	        # If you really, really, REALLY want to watch what is going on.
	        echo "Hang on for a wild ride."
	        set -x
	        ;;
	    C)
	        # Skip removal of data files
	        CLEANUP=0
	        ;;
	    \?)
	        echo "Invalid option" >&2
	        echo ""
	        exit 1
	        ;;
	    :)
	        echo "Option -$OPTARG requires an argument." >&2
	        exit 1
	        ;;
    esac
done

function testVerbose {
    JFILE=$1
    SFILE=$2

    diff ${DIFF_OPTIONS} ${JFILE} ${SFILE} > /dev/null

    if [ -s ${SFILE} ]
    then
        PTS=1
        echo -e "\t*** verbose looks fine ***  +${PTS}"
        ((TOTAL_POINTS+=${PTS}))
    else
        echo -e "\t*** verbose looks sad ***  +0"
    fi
    
    # if [ $? -eq 0 ]
    # then
    #     PTS=1
    #     echo -e "\t*** verbose compared the same ***  +${PTS}"
    #     ((TOTAL_POINTS+=${PTS}))
    # else
    #     echo -e "\t--- verbose did not compare the same ---"
    #     CLEANUP=0
        
    #     DIFF_COUNT=$(diff ${DIFF_OPTIONS} J-${FILE} S-${FILE} | wc -l)
    #     echo -e "\tline diff count: ${DIFF_COUNT}"
        
    #     echo -e "\ttry this: diff ${DIFF_OPTIONS} -y ${JFILE} ${SFILE} | less"
    #     LC=$(wc -l < S-${FILE})
    #     if [ ${LC} -eq 1 ]
    #     then
    #         echo -e "\tOnly one line of output. You probably did not read all the input."
    #     fi
    # fi
}

function testConfig {
    FILE=$1
    shift
    EXIT_VAL=$1
    shift
    OPTIONS=$*

    echo -e "\n\nComparison with options: ${OPTIONS}"

    #echo "${SDIR}/${SEBM} ${OPTIONS}"
    timeout --preserve-status ${TIMEOUT} ${SDIR}/${SEBM} ${OPTIONS} > S-${FILE} 2> S-${FILE}.err
    EV=$?
    if [ ${EV} -eq 124 ]
    then
        echo ">>> command timed out - this is very bad <<<   ./${SEBM} ${OPTIONS} < ${FILE}"
        return
    fi
    if [ ${EV} -ne ${EXIT_VAL} ]
    then
        echo "  --- wrong exit value ${EV} should be ${EXIT_VAL} ---"
    else
        PTS=1
        echo -e "\t*** correct exit value ${EV} ***  +${PTS}"
        #echo "   correct exit value ${EV} should be ${EXIT_VAL}"
        ((TOTAL_POINTS+=${PTS}))
    fi
    
    ${JDIR}/${SEBM} ${OPTIONS} > J-${FILE} 2> J-${FILE}.err

    diff ${DIFF_OPTIONS} J-${FILE} S-${FILE} > /dev/null

    if [ $? -eq 0 ]
    then
        PTS=3
        echo -e "\t*** output is good ***  +${PTS}"
        ((TOTAL_POINTS+=${PTS}))
    else
        echo -e "\t--- did not compare the same ---"
        CLEANUP=0
        
        DIFF_COUNT=$(diff ${DIFF_OPTIONS} J-${FILE} S-${FILE} | wc -l)
        echo -e "\tline diff count: ${DIFF_COUNT}"
        
        echo -e "\ttry this: diff ${DIFF_OPTIONS} -y J-${FILE} S-${FILE} | less"
        LC=$(wc -l < S-${FILE})
        if [ ${LC} -eq 1 ]
        then
            echo -e "\tOnly one line of output. You probably did not read all the input."
        fi
    fi
}

rm -f *.o ${SEBM}
make ${SEBM}

if [ ! -e ${SEBM} ]
then
    echo "cannot find ${SEBM}"
    exit 1
fi

testConfig 1.txt 0 "-S         8   -E     1 -B       4 -m   10"
testConfig 2.txt 0 -m16 -B4 -S8 -E1
testConfig 3.txt 0 "  -m  20 -E1 -S8 -B  4"

testConfig 4.txt 0 "-S         8   -E     4 -B       4 -m   10"
testConfig 5.txt 0 -m16 -B8 -S8 -E4
testConfig 6.txt 0 "    -m  24  -E4 -S 8 -B 8"

testConfig 7.txt 0 "-S         1   -E     4  -B       4 -m   10"
testConfig 8.txt 0 -m16 -B8 -S1 -E4
testConfig 9.txt 0 "  -m   32  -E4 -S 1 -B 8"

testConfig 10.txt 0 "  -m2 -m   64  -E   16 -S 32 -B 64"
testConfig 11.txt 0 "  -S 0 -m   64  -S 32 -E16 -B 64"
testConfig 12.txt 0 "  -m 10 -B-1 -E 0 -E-1 -E16 -S1 -S 32 -B 64 -m64"

testConfig h1.txt 0 "  -m   32  -E4 -S 1 -B 8 -h"
testConfig h2.txt 0 "-h  -m   32  -E4 -S 1 -B 8"

testConfig e1.txt 1 "-E4 -S 1 -B 8"
testConfig e2.txt 1 " -m   32  -E4 -B 8"

testConfig h3.txt 2 "  -m   32  -E4 -S 1 -B -8"
testConfig h4.txt 2 "-m   -32  -E4 -S 1 -B 8"

testConfig e5.txt 3 "  -m   1  -E4 -S 1 -B 8"
testConfig e6.txt 3 "  -m   1  -E4 -S 1 -B 8"

testConfig e7.txt 4 "-j  -m   32  -E4 -S 1 -B 8"
testConfig e8.txt 4 " -m   32  -E4 -S 1 -B 8   -j"


testConfig v1.txt 0 "-v  -m   10  -E4 -S 1 -B 8"
testVerbose J-v1.txt.err S-v1.txt.err
testConfig v2.txt 0 "  -m   10  -E4 -v -S 1 -B 8"
testVerbose J-v2.txt.err S-v2.txt.err


echo -e "\n\nTotal points: ${TOTAL_POINTS} out of ${OUT_OF} possible."

if [ ${CLEANUP} -eq 1 ]
then
    rm [JS]-*.txt [JS]-*.txt.err
fi
