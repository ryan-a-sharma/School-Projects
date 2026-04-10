#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <libgen.h>
#include <stdbool.h>


#define LEN 1024

void print_help(void);
void verbose(char *, int, int, int, int , int);
//void h2f(int, int, int);

int main(int argc, char *argv[])
{
	FILE *ifile = stdin;
	int opt = 0;
	
	int bits = 32;
	long exp_bit = 8;
	long frac_bit = 23;
	int exp_bias = 127;
	double frac_add = 1;

	bool v = false;
	bool m = false;
//	bool i = false;
	
	char buf[LEN] = {0};
	//char bin[LEN] = {0};
	char *file_name = "stdin";

	while ((opt = getopt(argc, argv, "i:dhbme:E:f:F:vH")) != -1)
	{
		switch(opt)
		{
			case 'i':
				file_name = optarg;
				ifile = fopen(file_name, "r");
				if(!ifile)
				{
					fprintf(stderr,"could not open file: %s\n", file_name);
					exit(EXIT_FAILURE);
				}
				break;
			
			case 'v':
				v = true;
				break;

			case 'H':
				print_help();
				exit(EXIT_SUCCESS);
				break;
			
			case 'd':
				bits = 64;
				exp_bit = 11;
				exp_bias = 1023;
				frac_bit = 52;		
				break;

			case 'h':
				bits = 16;
				exp_bit = 5;
				exp_bias = 15;
				frac_bit = 10;		
				break;

			case 'b':
				bits = 16;
				exp_bit = 8;
				exp_bias = 127;
				frac_bit = 7;		
				break;

			case 'm':
				bits = 8;
				exp_bit = 4;
				exp_bias = -2;
				frac_bit = 3;
				m = true;	
				break;

			case 'e':	
				if(!optarg)
				{
					fprintf(stderr,"./hex-2-float: option requires an argument -- '%c'\n", opt);
					exit(EXIT_FAILURE);
				}
				
				sscanf(optarg, "%ld", &exp_bit);
				break;

			case 'E':
				if(!optarg)
				{
					fprintf(stderr,"./hex-2-float: option requires an argument -- '%c'\n", opt);
					exit(EXIT_FAILURE);
				}
					
				sscanf(optarg, "%d", &exp_bias);
				break;

			case 'f':
				if(!optarg)
				{
					fprintf(stderr,"./hex-2-float: option requires an argument -- '%c'\n", opt);
					exit(EXIT_FAILURE);
				}
				
				sscanf(optarg, "%ld", &frac_bit);
				break;

			case 'F':
				if(!optarg)
				{
					fprintf(stderr,"./hex-2-float: option requires an argument -- '%c'\n", opt);
					exit(EXIT_FAILURE);
				}
				
				sscanf(optarg, "%lf", &frac_add);
				break;

			default:
				printf("Usage: ./hex-2-float unrecognized command line option, exiting ...");
				exit(EXIT_FAILURE);
				break;
		}	
	}

	if(!m)
	{
		bits = 1 + exp_bit + frac_bit;	
		exp_bias = pow(2, exp_bit - 1) -1;
	}

	if(v)
		verbose(file_name, bits, exp_bit, exp_bias, frac_bit, frac_add);
	
	while(fgets(buf, LEN, ifile))
	{
		unsigned long ub_exp  = 0;
		int E = 0;
		double p_frac = 0.0;
		double frac = 0.0;
		double M = 0.0;
		double power = (exp_bit - 1);
		double smul = 1.0;
		double val = 0.0;

		unsigned long uv = 0x0;
		unsigned long sign = 0x0;
			
		unsigned long vmask = 0x1Lu << (exp_bit + frac_bit);
		unsigned long smask = 1Lu << (exp_bit + frac_bit);
		unsigned long emask = 1Lu;
		unsigned long fmask = 0x0Lu;

		//Mask setting
		for(int i = 0; i < power; ++i)
		{
			emask <<= 1L;
			emask |= 0x1Lu;
		}
		emask <<= frac_bit;
		
		for(int i = 0; i < frac_bit; ++i)
		{
			fmask <<= 1L;
			fmask |= 0x1Lu;
		}

		//buf[strlen(buf) - 1] = '\0';

		
		if(sscanf(buf, "%lx", &uv) != 1)
		{
			uv = 0.0;
		}
		
		sign = uv & smask;
		smul = (sign)? -1. : 1.;

		ub_exp = uv & emask;
		
		p_frac = uv & fmask;

		val = uv & vmask;
		
		printf("%s", buf);

///////////////////////////////	
		//Bits printing	
		printf("\t%d ", (uv & vmask) ? 1 : 0);
		for (int i = exp_bit; i > 0; --i) {
			vmask >>= 1;
			printf("%d", (uv & vmask) ? 1 : 0);
		}

		printf(" ");
		for (int i = frac_bit; i > 0; i--) {
			vmask >>= 1;
			printf("%d", (uv & vmask) ? 1 : 0);
		}
		printf("\n");
		//format print
		printf("\ts ");

		for(int i = 0; i < exp_bit; ++i)
		{
			printf("e");
		}
		printf(" ");
		for(int i = 0; i < frac_bit; ++i)
		{
			printf("f");
		}
		printf("\n");

///////////////////////////////

		if (ub_exp == 0)
		{
			printf("\tdenormalized value\n");
			(sign)?printf("\tsign:\t\tnegative\n"):printf("\tsign:\t\tpositive\n");
		
			printf("\tbias:\t\t%-10d", exp_bias);
			
			ub_exp >>= frac_bit;
			printf("\n\tunbiased exp:\t%-10lu", ub_exp);
			
			E = 1 - exp_bias;
			printf("\n\tE:\t\t%-10d\n", E);
	
			frac = p_frac * pow(2, -frac_bit);
			printf("\tfrac:\t\t%.20lf\n", frac);
			
			M = frac;
			printf("\tM:\t\t%.20lf\n", M);
			
			val = smul * frac * pow(2, E);	
			printf("\tvalue:\t\t%.20lf\n", val);
			printf("\tvalue:\t\t%.20e\n\n", val);

		}

		else if (ub_exp == emask)
		{
			printf("\tspecial value\n");
			if (p_frac == 0 && sign) printf("\tnegative infinity\n\n");
			else if (p_frac == 0) printf("\tpositive infinity\n\n");
			else printf("\tNaN\n\n");
		}

		else 
		{
			printf("\tnormalized value\n");
			(sign)?printf("\tsign:\t\tnegative\n"):printf("\tsign:\t\tpositive\n");
			
			printf("\tbias:\t\t%-10d", exp_bias);
			
			ub_exp >>= frac_bit;
			printf("\n\tunbiased exp:\t%-10ld", ub_exp);
			
			E = ub_exp - exp_bias;
			printf("\n\tE:\t\t%-10d", E);
			
			frac = p_frac * pow(2, -frac_bit);
			printf("\n\tfrac:\t\t%.20lf\n", frac);
			
			M = frac + frac_add;
			printf("\tM:\t\t%.20lf\n", M);
			
			val = smul * M * pow(2, E);	
			printf("\tvalue:\t\t%.20lf\n", val);
			printf("\tvalue:\t\t%.20e\n\n", val);


		}

		//printf("%lf %lf %lf %lf %lf %lf", ub_exp, p_frac, val, smul, E, frac);

	}


	exit(EXIT_SUCCESS);
}


void print_help(void)
{
	printf("Usage: ./hex-2-float [OPTION ...]\n");
	printf("\t    Settings default to single precision (float, 32-bits, 1-8-23)\n");
	printf("\t    Input defaults to stdin if -i <file_name> is not used\n");
	printf("\t    Unless otherwise specified, the bias follows IEEE 754 rules\n");
	printf("\t-i <file_name> specify the name of the input file\n");
	printf("\t-d   use settings for double precision (double, 64-bits, 1-11-52)\n");
	printf("\t-h   use settings for half precision (_Float16, 16-bits, 1-5-10)\n");
	printf("\t-b   use settings for half precision (bfloat16, 16-bits, 1-8-7)\n");
	printf("\t-m   use settings for quarter precision (minifloat, 8-bits, 1-4-3  bias -2)\n");
	printf("\t-e # set the number of bits to use for the exponent\n");
	printf("\t-E # set the value used for the exponent bias\n");
	printf("\t-f # set the number of bits to use for the fraction\n");
	printf("\t-F # set the value to add to the fraction (unstored fraction bits, normalized form)\n");
	printf("\t-B   read the input as binary. Spaces are okay between fields, but no trailing comments (eg 1 001 1101)\n");
	printf("\t-v   print the settings (to stderr) before reading input\n");
	printf("\t-H   display this most wonderful message and exit\n");
}

void verbose(char *file_name, int bits, int exp_bits, int exp_bias, int frac_bits, int frac_add)
{
	fprintf(stderr, "\tinput file\t: %s", file_name);
	fprintf(stderr, "\n\ttotal bits\t: %d\n" , bits);
	fprintf(stderr, "\texponent bits\t: %d\n", exp_bits);
	fprintf(stderr, "\texponent bias\t: %d\n", exp_bias);
	fprintf(stderr, "\tfraction bits\t: %d\n", frac_bits);
	fprintf(stderr, "\tfraction add\t: %d\n", frac_add);
	fprintf(stderr, "\tread binary\t: no\n");
	fprintf(stderr, "\tverbose\t\t: yes\n\n");
}








