#include "list.h"

//This is the main cpp file and will run the program and acts as the manager of the functions
/*******************************************************************************
  Ryan Sharma
  cs 163-001 program #1
  April 20, 2023
  this program is to practice ADT's. We will be creating an ADT to manage a
  vacation / trip planner. The planner will keep track of the activities planned
  as well as the day the activites will occur. There will also be a search feature
  and various functions to manage the list (deleting/adding days)
 ********************************************************************************/

int main()
{
	list test;
	day item;
	act new_act;
	int opt = 0;	//opt short for option
	int result = 0;	//Shows the return result of the functions
	char input [MAX] = {'\0'};	//Temporary input array for dynamic allocation
	char act_day [MAX] = {'\0'};
	char day_to_find [MAX] = {'\0'};
	char day_to_del [MAX] = {'\0'};
	char act_to_find [MAX] = {'\0'};



	cout << "Welcome to the client test program\n";
	use_menu(opt);
	while(opt != 7)
	{
		while(opt > 7 || opt < 1)
		{
			cerr << "enter a num 1-7\n";
			use_menu(opt);
		}

		if(opt == 1)
		{	
			clear(input);
			cout << "Enter the name of your day: ";
			cin.get(input, 100, '\n');
			cin.ignore(100, '\n');

			result = test.add_day(input);
		}

		else if(opt == 2)
		{	
			result = test.show_days();
		}

		else if(opt == 3)
		{	
			clear(input);	
			cout << "Enter the name of the day the to add the activity: ";
			cin.get(input, MAX, '\n');
			cin.ignore(100, '\n');
			strcpy(act_day, input);
			
			clear(input);

			
			cout << "enter the name of the activity: ";
			cin.get(input, MAX, '\n');
			cin.ignore(100, '\n');
			new_act.name = new char[strlen(input) + 1];
			strcpy(new_act.name, input);
			clear(input);

			cout << "enter the 24 hour time of the activity (00:00 - 23:59): ";
			cin.get(input, MAX, '\n');
			cin.ignore(100, '\n');
			new_act.time = new char[strlen(input) + 1];
                        strcpy(new_act.time, input);
                        clear(input);

			cout << "enter the location of the activity: ";
			cin.get(input, MAX, '\n');
			cin.ignore(100, '\n');
			new_act.loc = new char[strlen(input) + 1];
                        strcpy(new_act.loc, input);
                        clear(input);

			result = test.add_act(new_act, act_day);
		}

		else if(opt == 4)
		{	
			cout << "Enter the name of the day to show activities for: ";	
			cin.get(day_to_find, MAX, '\n');
			cin.ignore(100, '\n');
			result = test.show_day_acts(day_to_find);
		}
		else if(opt == 5)
		{	
			cout << "Enter the name of the day to delete: ";
			cin.get(day_to_del, MAX, '\n');
			cin.ignore(100, '\n');
			result = test.del_day(day_to_del);
		}
		else if(opt == 6)
		{
			cout << "Enter the name of the activity to find: ";
			cin.get(act_to_find, MAX, '\n');
			cin.ignore(100, '\n');
			result = test.find_act_day(act_to_find);
		}

		use_menu(opt);
	}
	 
	system("clear");
	cout << "-end-";
	return 0;
}


//Gets user opt and shows a menu
void use_menu(int & opt)
{
	cout << "\n[1] add_day\n[2] show_days\n[3] add_act\n[4] show_day_acts"
		<< "\n[5] del_day\n[6] find_act_day\n[7] exit\n\nEnter option: ";
	cin >> opt;
	cin.ignore(100, '\n');
}



//clears the temp holder
void clear(char input [])
{
	for(int i = 0; i < MAX; ++i){input[i] = '\0';}
}
