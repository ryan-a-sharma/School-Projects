#include <stdio.h>
#include <string.h>
#define LEN 501

int main(void)
{
	char input[LEN] = {'\0'};
	int type = 0;
	char *tok;
	int i = 0;


	scanf("%d", &type);
	getchar();
	switch(type)
	{
		case 8:
			printf("octal input\n");
			while(fgets(input, LEN, stdin))
			{
				tok = strtok(input, " ");
				while(tok != NULL)
				{
					sscanf(tok, "%o", &i);
					if(i == 0){break;}
					else{printf("%c", i);}
					tok = strtok(NULL, " ");
				}
				printf("\n");		
			}

			break;
	
		case 10:
			printf("decimal input\n");
			while(fgets(input, LEN, stdin))
			{
				tok = strtok(input, " ");
				while(tok != NULL)
				{
					sscanf(tok, "%d", &i);
					if(i == 0){break;}
					else{printf("%c", i);}
					tok = strtok(NULL, " ");
				}
				printf("\n");		
			}

			break;

		case 16:
			printf("hex input\n");
			while(fgets(input, LEN, stdin))
			{
				tok = strtok(input, " ");
				while(tok != NULL)
				{
					sscanf(tok, "%x", &i);
					if(i == 0){break;}
					else{printf("%c", i);}
					tok = strtok(NULL, " ");
				}
				printf("\n");		
			}
			
			break;

		default: 		
			printf("base not recognized\n");
	}	
			
			
			
			
			
	return 0;
}
