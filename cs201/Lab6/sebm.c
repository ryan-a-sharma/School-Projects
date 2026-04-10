#include "stdio.h"
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <libgen.h>

void help(void);
void verbose(int, int, int, int);

int main(int argc, char *argv[])
{
	int fail = 0;
	int v = 0;

	int S = 0;
	int E = 0;
	int B = 0;
	int m = 0;

	int t = 0;
	int s = 0;
	int b = 0;

	char opt = '\0';

	while ((opt = getopt(argc, argv, "S:E:B:m:hv")) != -1)
	{
		switch(opt)
		{
			case 'S':
				if(!optarg)
				{
					fprintf(stderr,"./sebm: option requires an argument -- '%c'\n", opt);
					help();
					exit(EXIT_FAILURE);
				}

				sscanf(optarg, "%d", &S);
				break;
			
			case 'E':
				if(!optarg)
				{
					fprintf(stderr,"./sebm: option requires an argument -- '%c'\n", opt);
					help();
					exit(EXIT_FAILURE);
				}

				sscanf(optarg, "%d", &E);
				break;

			case 'B':
				if(!optarg)
				{
					fprintf(stderr,"./sebm: option requires an argument -- '%c'\n", opt);
					help();
					exit(EXIT_FAILURE);
				}

				sscanf(optarg, "%d", &B);
				break;

			case 'm':
				if(!optarg)
				{
					fprintf(stderr,"./sebm: option requires an argument -- '%c'\n", opt);
					help();
					exit(EXIT_FAILURE);
				}

				sscanf(optarg, "%d", &m);
				break;
			
			case 'v':
				v = 1;
				break;
			
			case 'h':
				help();					
				exit(EXIT_SUCCESS);

			default:
				fail = 1;
				fprintf(stderr, "./sebm: invalid option -- '%c'\n", opt);
		}
	}

	if(S < 0 || E < 0 || B < 0 || m < 0)
	{
		printf("Configuration invalid.\n");
		help();
		exit(2);
	}

	if(fail)
	{	
		printf("Invalid command line option.\n");	
		help();
		exit(4);
	}

	if(!S || !E || !B || !m)
	{
		printf("Configuration option missing.\n");
		help();
		exit(EXIT_FAILURE);
	}

	s = log2(S);
	b = log2(B);
	t = m - (s + b);
	
	if(v) verbose(S, E, B, m);
	if(t < 1)
	{
		printf("Configuration invalid. You need more address bits.\n");
		help();
		exit(3);
	}

	printf("Given a cache of (S,E,B,m) = (%d,%d,%d,%d)\n", S, E, B, m);
	printf("\t\t (s,t,b,m) = (%d,%d,%d,%d)\n", s, t, b, m);
	
	printf("\t\t ");
	if(S == 1) printf("Fully associative cache\n");
	else if(E == 1) printf("Direct mapped cache\n");
	else printf("%d-way associative cache\n", E);
	
	printf("\tHow many bits are in the address? m = %d\n", m);
	printf("\tHow many bytes are in a block? B = %d\n", B);
	printf("\tHow many bits are required for the block offset? b = %d\n", b);
	printf("\tHow many sets are in the cache? S = %d\n", S);
	printf("\tHow many bits are required for the set selector? s = %d\n", s);
	printf("\tHow many blocks are in a set? E = %d\n", E);
	printf("\tHow many bits are required for the block selector? 0\n");
	printf("\tHow many bits are in the tag? t = %d\n\n", t);
	
	printf("\tAddress bits distribution\n\t");
	
	for(int i = 0; i < t; ++i)
	{
		printf("t");
		if(i == t - 1) printf(" ");
	}	
	
	for(int i = 0; i < s; ++i)
	{
		printf("s");
		if(i == s - 1) printf(" ");
	}

	for(int i = 0; i < b; ++i) printf("o");
	printf("\n");

	printf("Total bytes in cache: %d\n", S * E * B);

	return EXIT_SUCCESS;
}


void help(void)
{
	printf("Usage: sebm S:E:B:m:vh\n");
	printf("  -S #    number of sets in cache (required > 1)\n");	
	printf("  -E #    number of blocks in set (required > 1)\n");	
	printf("  -B #    number of bytes in block (required > 1)\n");	
	printf("  -m #    number of bits in address (required > 1)\n");
	printf("  -h      helpful text\n");
	printf("  -v      verbose\n");
}


void verbose(int S, int E, int B, int m)
{
	fprintf(stderr, "config (S,E,B,m) = (%d,%d,%d,%d)\n", S, E, B, m);
	
}

