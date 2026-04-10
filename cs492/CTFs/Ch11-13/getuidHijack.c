#include <sys/types.h>

uid_t getuid(void) {return 447553;}

/**************************************************************************************************

steps to solving this ctf:

1. 	Write a function that will effectively return the desired uid that will overide getuid()

2. 	Compile program:
	gcc 
		-fPIC	# Position Independent Code
		-shared	# shared output library
		-m32	# 32bit architecture (used in these CTFs)
		-o	# .o file
		<program_name>.so <program_name>.c

3.	use LD_PRELOAD to load created .so file:
	LD_PRELOAD=$PWD/<program_name>.so <command>	
	LD_PRELOAD=$PWD/<program_name>.so ./Ch11MalBeh_LdPreloadGetUID

**************************************************************************************************/
