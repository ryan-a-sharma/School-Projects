#include <stdio.h>

#define LEN 100


int
main(void)
{

	{
		//strings
		char str1[LEN] = {'\0'};
		char str2[LEN] = {'\0'};
		char str3[LEN] = {'\0'};
		int matched = 0;

		printf("--strings\n");
		fgets(str1, LEN, stdin);
		printf(">>%s<<\n", str1);

		scanf("%s", str2);
		printf(">>%s<<\n", str2);

		scanf("%s %s", str2, str3);
                printf(">>%s %s<<\n",str2, str3);

		printf("-- 3 strings\n");
		matched = scanf("%s %s %s", str1, str2, str3);
		printf(">>%s %s %s<< %d\n", str1, str2, str3, matched);
	}

	{
		//ints
		int matched = 0;
		int i = 0;
		int u = 0;

		printf("--integers\n");
		scanf("%i", &i);
		printf("%i\n", i);

		printf("--hex\n");
		scanf("%x", &u);
		printf("%u\n", u);

		scanf("%x", &u);
		printf("%x\n", u);

		printf("--bogus hex\n");
		matched = scanf("%x", &u);
		printf("%x %d\n", u, matched);

	}
	
	{
		char clean[LEN] = {'\0'};

		fgets(clean, LEN, stdin);
	}
	{
		float f = 0.0;

		printf("--float\n");
		scanf("%f", &f);
		printf("%.2f\n", f);
	}

	return 0;
}
