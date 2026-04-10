//gcc -Wall fibi.c -o fibi


#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	long n = 0;
	unsigned long t0 = 0ul;
	unsigned long t1 = 1ul;
	unsigned long next_fib = t0 + t1;

	if (argc < 2)
	{
		printf("Must give value on command line\n");
		exit(EXIT_FAILURE);
	}

	n = strtol(argv[1], NULL, 10);
	if(n > 93 || n < 1)
	{
		printf("Enter a number between 1 and 93 (inclusive)\n");
		exit(EXIT_FAILURE);
	}

	for (long i = 2; i <= n; ++i)
	{
		printf("%6ld: %lu\n", i, next_fib);
		t0 = t1;
		t1 = next_fib;
		next_fib = t0 + t1;
	}	


	return EXIT_SUCCESS;
}
