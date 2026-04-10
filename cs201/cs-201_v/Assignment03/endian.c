#include <stdio.h>
#include <stdlib.h>


int main(void)
{
	unsigned short endian = 1;
	char *ecp = (char *) &endian;

	if (ecp[0] == '\0'){printf("BIG ENDIAN\n");}
	else{printf("little endian\n");}
		
	return EXIT_SUCCESS;
}
