#include <stdio.h>


int
main(void)
{
	{
		//strings
		char *str1 = "hello*";
		char str2[] = "helo[]";
		char str3[20] = "hello!";

		puts(str1);
		printf(">>%s<< %%s\n", str1);
		printf(">>%15s<< %%15s\n", str2);
		printf(">>%-15s<< %%-15s\n", str3);
		printf(">>%3s<< small  %%3s\n", str1);

	}
	
	{
		//ints
		char ssi = 65;
		int i = 10;
		short si = 7;
		long li = 117;
		long long lli = 1117;
		unsigned ui = 5;

		printf("%d int %%d\n", i);
		printf("%hd short %%hd\n", si);
		printf("%hhd char as int %%hhd\n", ssi);
		printf("%ld long %%ld\n", li);
		printf("%lld long long %%lld\n",lli);

		printf("%c char %%c\n", ssi);

		printf("%u unsigned %%u\n", ui);

		printf(">>%10d<< %%10d\n", i);
		printf(">>%-10d<< %%-10d\n", i);
		printf(">>%010d<< %%010d\n", i);

		printf(">>%#o<< octal %%#o\n", i);
		printf(">>%#x<< hex %%#x\n", i);
		printf(">>%#X<< hex %%#X\n", i);

		printf(">>%p<< pointer %%p\n", (void *) &i);
	}
	
	{
		//floats
		float f = 3.14;
		double d = 6.28;
		long double ld = 12.56;
		
		printf("%f float %%d\n", f);
		printf("%lf douvle %%lf\n" ,d);
		printf("%Lf long douvle %%Lf\n", ld);

		printf(">>%8.3f<< float %%8.3f\n", f);
		printf(">>%08.3f<< float %%08.3f\n", f);
		printf(">>%+-8.3f<< float %%+-8.3f\n", f);

		printf(">>%14.5e<< float %%14.5e\n", 10000 * f);
	}

	return 0;
}
