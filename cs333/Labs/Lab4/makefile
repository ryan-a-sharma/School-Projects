CC=gcc
DEBUG=-g

CFLAGS= -Wall -Wextra -Wshadow -Wunreachable-code \
	-Wredundant-decls -Wmissing-declarations \
	-Wold-style-definition -Wmissing-prototypes \
	-Wdeclaration-after-statement -Wno-return-local-addr \
	-Wunsafe-loop-optimizations -Wuninitialized -Werror \
	-Wno-unused-parameter \
	-Wno-string-compare -Wno-stringop-overflow \
	-Wno-stringop-overread -Wno-stringop-truncation

PROG=thread_hash

all: $(PROG)

$(PROG): $(PROG).o
	$(CC) -o $(CFLAGS) -o $(PROG) $(PROG).o -lcrypt

$(PROG).o: $(PROG).c
	$(CC) $(CFLAGS) -c $<


clean cls:
	rm -f $(PROG) *.o *~ \#*

dry:
	rm -f $(PROG) *.o *.txt *.out *.err *.log *.cracked *.plain *~ \#*

TAR_FILE = ${LOGNAME}_$(PROG).tar.gz
tar:
	rm -f $(TAR_FILE)
	tar cvaf $(TAR_FILE) *.c makefile
	tar tvaf $(TAR_FILE)
