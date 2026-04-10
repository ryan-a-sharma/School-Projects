CC = gcc
DBG = -g

CFLAGS = -Wall -Wshadow -Wunreachable-code -Wredundant-decls -Wmissing-declarations \
	-Wold-style-definition -Wmissing-prototypes -Wdeclaration-after-statement -Wextra -Werror \
	-Wpedantic 


PROG1 = float-2-hex
PROG2 = hex-2-float

PROGS = $(PROG1) $(PROG2)

all: $(PROGS)

$(PROG1): $(PROG1).o
	$(CC) $(CFLAGS) -o $@ $^
	chmod a+rx $@
	strip $@

$(PROG2): $(PROG2).o
	$(CC) $(CFLAGS) -o $@ $^ -lm
	chmod a+rx $@
	strip $@

$(PROG1).o: $(PROG1).c
	$(CC) $(CFLAGS) -c $< -o $@

$(PROG2).o: $(PROG2).c
	$(CC) $(CFLAGS) -c $< -o $@



# this must clean up all the editor dross, remove the executables and .o files
clean cls:
	rm -f $(PROGS) *.o *~ \#*

tar:
	tar cvfa Lab5.tar.gz *.[c] ?akefile
