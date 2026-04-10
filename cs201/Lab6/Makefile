CC = gcc
DBG = -g

CFLAGS = -Wall -Wshadow -Wunreachable-code -Wredundant-decls -Wmissing-declarations \
	-Wold-style-definition -Wmissing-prototypes -Wdeclaration-after-statement -Wextra -Werror \
	-Wpedantic 


PROG1 = sebm

PROGS = $(PROG1)

all: $(PROGS)

$(PROG1): $(PROG1).o
	$(CC) $(CFLAGS) -o $@ $^ -lm
	chmod a+rx $@
	strip $@

$(PROG1).o: $(PROG1).c
	$(CC) $(CFLAGS) -c $< -o $@


# this must clean up all the editor dross, remove the executables and .o files
clean cls:
	rm -f $(PROGS) *.o *~ \#*

tar:
	tar cvfa Lab6.tar.gz *.[c] ?akefile
