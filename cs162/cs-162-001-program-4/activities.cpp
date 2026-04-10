#include "fun_activities.h"

activity::activity()
{
	name[0] = '\0';
	location[0] = '\0';
	recommend[0] = '\0';
	difficulty = 0;
	day = 0;
	size= 0;
	capacity = 0;
	items = nullptr;
}

activity::~activity()
{
	delete [] items;
	system("clear");
	cout << "You've reached the end...";	
}

void activity::new_activity(stored items[], int & capacity, int size) 
{
	int i = capacity;
	if(i < size)
	{	
		//Gets Name
		cout << "Enter the name of the activity: ";
		cin.get(items[i].name, NAME, '\n');
		cin.ignore(100, '\n');

		//Gets Location
		cout << "Enter the location: ";
		cin.get(items[i].location, LOC, '\n');
		cin.ignore(100, '\n');

		//Gets Recommended things
		cout << "Enter any recommened items: ";
		cin.get(items[i].recommend, REC, '\n');
		cin.ignore(100, '\n');
		
		//Gets the difficulty
		cout << "Enter the level of difficulty for this item (integers 1-10 only): ";
		cin >> items[i].difficulty;
		cin.ignore(100, '\n');

		//Gets the day the activity will take place
		cout << "Enter the day the activity will take place (integers 0 and above): ";
		cin >> items[i].day;
		cin.ignore(100, '\n');
		
		++capacity;
	}
	
	else
	{	
		cout << "Too many activities. Re-run the program to edit the max number of activities." << endl;
	}
}

void activity::display(stored items[], int capacity)
{
	 //Displays what was entered
	for (int i = 0; i < capacity; ++i)
	{	
        	cout << " Name: " << items[i].name << '|' << " Location: " << items[i].location << '|'
             	     << " Recommended Items: " << items[i].recommend << '|'
                     << " Difficulty: " << items[i].difficulty << '|' << " Day: " << items[i].day << endl;
	}
}

//Gets the array size for dynamic allocation
int activity::get_num_activities()
{
	cout << "Enter the number of activites you plan on doing (integers only): ";
	cin >> size;
	cin.ignore(100, '\n');

	return size;
}

//Prints the menu and gets a choice
char activity::do_menu()
{
	char menu_choice = '\0';
	
	cout << "[a] New Activity\n[b] Display all items\n[c] Find difficulty\n" << endl;
	cout << "Enter a menu option (or x to quit): ";
	cin >> menu_choice;
	cin.ignore(100, '\n');

	return tolower(menu_choice);
}

void activity::find_difficulty(stored items[], int capacity)
{
	int search_entry {0};
	int match_count {0};
	cout << "Enter the difficuly level to find: ";
	cin >> search_entry;
	for (int i = 0; i < capacity; ++i)
	{
		if(search_entry == items[i].difficulty)
		{
			cout << " Name: " << items[i].name << '|' << " Location: " << items[i].location << '|'
                     	     << " Recommended Items: " << items[i].recommend << '|'
                             << " Difficulty: " << items[i].difficulty << '|' << " Day: " << items[i].day << endl;
			++match_count;
		}
	}
	if (match_count == 0)
	{cout << "No matches were found." << endl;}
}
