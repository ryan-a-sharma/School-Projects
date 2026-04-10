#include "fun_activities.h"


int main()
{	
	//create object of class activity
	activity plan;
	stored * items;
		
	int size {0};
	int capacity{0};
	char menu_choice = '\0';
	
	//creates the array of items that will be stored
	size = plan.get_num_activities();

	items = new stored[size];
	
	menu_choice = plan.do_menu();
	while(menu_choice != 'x')
	{	
		system("clear");	
		if(menu_choice == 'a')
		{plan.new_activity(items, capacity, size);}
		
		else if(menu_choice == 'b')
		{plan.display(items, size);}

		else if(menu_choice == 'c')
		{plan.find_difficulty(items, capacity);}
		
		menu_choice = plan.do_menu();
	}

}
