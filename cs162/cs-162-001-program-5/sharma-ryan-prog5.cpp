#include "members.h"

int main()
{
	list func;	//func short for function
	food_cart info;
	char menu {'\0'};

	menu = func.get_menu();	
	while(menu != 'x')
	{
		if(menu == 'a')
		{	
			system("clear");
			func.get_info(info);
			func.add_info(info);
			system("clear");
			cout << "\nEntry saved\n";
		}
		else if (menu == 'b')
		{
			system("clear");
			func.display();
		}
		menu = func.get_menu();
	}
	system("clear");
	cout << "Nothing else to see here...";	
}
