#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	printf("The value of argc is: %d\n", argc);

	printf("The value of argv[0] is: %s\n", argv[0]);

	for (int i = 1; i < argc; i++)
	{
		printf("\tThe value of argv[%d] is: %s\n", i, argv[i]);
	}	
	
	

	return EXIT_SUCCESS;
}
