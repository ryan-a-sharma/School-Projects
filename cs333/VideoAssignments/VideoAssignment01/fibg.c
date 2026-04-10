//gcc -Wall fibg.c -o fibg -lgmp

#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>

int main(int argc, char *argv[])
{
	int n = 0;
	int result = 0;
	mpz_t t0;
	mpz_t t1;
	mpz_t next_fib;

	mpz_init_set_ui(t0, 0);
	mpz_init_set_ui(t1, 1);
	mpz_init_set_ui(next_fib, 1);

	if (argc < 2)
	{
		printf("Must give a value on command line\n");
		exit(EXIT_FAILURE);
	}

	//sscanf --> string scanf
	result = sscanf(argv[1], "%d", &n);
	if ((result == 0) || (n < 1))
	{
		printf("Cannot calculate fibonacci values less than 1\n");
		exit(EXIT_FAILURE);
	}

	//Z is a gmp type
	gmp_printf("%6d: %Zd\n", 0, t0);
	gmp_printf("%6d: %Zd\n", 1, t1);

	for (int i = 2; i <= n ; ++i)
	{
		gmp_printf("%6ld: %Zd\n", i, next_fib);
		mpz_set(t0, t1);
		mpz_set(t1, next_fib);
		mpz_add(next_fib, t0, t1);
	}

	return EXIT_SUCCESS;
}
