#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <libgen.h>


#define LEN 1024

void printHexFloat(char [], float num);
void printHexDouble(char [], double num);

int main(int argc, char *argv[])
{

	char buf[LEN] = {'\0'};
	
	if (argc > 1 && strcmp(argv[1], "-H") == 0) 
	{
		printf("Usage: ./float-2-hex [OPTION ...]\n");
		printf("\t-f convert the input into floats for hex output (this is the default)\n");
		printf("\t-d convert the input into doubles for hex output\n");
		printf("\t-H display this help message and exit\n");
		exit(EXIT_SUCCESS);

	}
 
	while(fgets(buf, LEN, stdin))
	{
		buf[strlen(buf) - 1] = '\0';
		if (argc > 1 && strcmp(argv[1], "-d") == 0) 
		{
			// Read and print double representation
			double d = 0;

			if (sscanf(buf, "%lf", &d) != 1) 
			{
				fprintf(stderr, "Failed to scan value from input <%s>\n", buf);
				exit(EXIT_FAILURE);
			}


			else
			{
				printHexDouble(buf, d);
				//printf("%-40s\t%.16le\t%.16f\t0x%016lx\n", buf, d, d, hex);
			}
		} 



		else 
		{
			// Read and print float representation
			float f = 0;

			if (sscanf(buf, "%f", &f) != 1) 
			{
				fprintf(stderr, "Failed to scan value from input <%s>\n", buf);
				exit(EXIT_FAILURE);
			}

			else
			{
				printHexFloat(buf, f);
			}

		}	

	}

	exit(EXIT_SUCCESS);
}


void printHexFloat(char *buf, float f) 
{
	unsigned int hex = *(unsigned int*) &f;
	//printf("Hexadecimal representation: 0x%08X\n", *hexRep);
	//printf("Float representation: %.2f\n", f);
	//printf("%-40s\t%.10e\t%.10f\t0x%08x\n");
	printf("%-40s\t%.10e\t%.10f\t0x%08x\n", buf, f, f, hex);
}

void printHexDouble(char *buf, double d) 
{
	long unsigned int hex = *(long unsigned int*) &d;
	//printf("Hexadecimal representation: 0x%016llX\n", *hexRep);
	//printf("Double representation: %.2lf\n", d);
	printf("%-40s\t%.16le\t%.16f\t0x%016lx\n", buf, d, d, hex);
}
