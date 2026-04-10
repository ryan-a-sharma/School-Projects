#include <stdio.h>

#define LEN 301

//I think I am overcomplicating the process of reading in a txt file
//Please let me know of the easier way later!


int main(void)
{		
	char input[LEN] = {'\0'};
	int null_index = 0;

	{	
		do
		{
			fgets(input, LEN, stdin);
			null_index = 0;
			if(input[0]!= '\0')
			{	
				printf("character output\n");
				for(int i = 0; input[i] != '\0' && i < LEN; ++i)
				{
					if(input[i] != '\n')
					{
						printf("%c ", input[i]);
					}
					if(input[i + 1] == '\0')
					{
						null_index = i + 1;
					}
				}
				
				printf("\noctal output\n");	
				for(int i = 0; input[i] != '\0' && i < LEN; ++i)
				{	
					if(input[i] != '\n')
					{
						printf("%#04o ", input[i]);
					}
				}
				
				printf("\ndecimal output\n");
				for(int i = 0; input[i] != '\0' && i < LEN; ++i)
				{
					if(input[i] != '\n')
					{
						printf("%3d ", input[i]);
					}
				}
				
				printf("\nhex output\n");
				for(int i = 0; input[i] != '\0' && i < LEN; ++i)
				{
					if(input[i] != '\n')
					{
						printf("%#04x ", input[i]);
					}
				}
				//Clear		
				for(int i = 0; i < LEN; ++i){input[i] = '\0';}
				
				printf("\n");
			}
		} while(null_index > 0);
	}

	return 0;
}
