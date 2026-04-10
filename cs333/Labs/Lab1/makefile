CC = gcc
DEBUG = -g

CFLAGS = -Wall -Wextra -Wshadow -Wunreachable-code \
	-Wredundant-decls -Wmissing-declarations \
	-Wold-style-definition -Wmissing-prototypes \
	-Wdeclaration-after-statement -Wno-return-local-addr \
	-Wunsafe-loop-optimizations -Wuninitialized -Werror \
	-Wno-unused-parameter

PROG1 = whodat

PROGS = $(PROG1)

all: $(PROGS)

$(PROG1): $(PROG1).o
	$(CC) $(CFLAGS) -o $@ $^
	chmod a+rx $@
	strip $@

$(PROG1).o: $(PROG1).c
	$(CC) $(CFLAGS) -c $< -o $@


# this must clean up all the editor dross, remove the executables and .o files
clean cls:
	rm -f $(PROGS) *.txt *.err *.out *.o *~ \#*

tar:
	tar cvfa Lab1.tar.gz whodat.c makefile whodat-test.bash
	#tar cvfa Lab1.tar.gz *.[c] makefile *.bash
