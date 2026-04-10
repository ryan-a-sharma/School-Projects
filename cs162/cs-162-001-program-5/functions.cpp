#include "members.h"

//Constructor and destructor respectively (top to bottom)
list::list() {head = nullptr;}

list::~list() 
{
	node * del = head;
	while(del)
	{
		node * next = del -> next;
		delete del;
		del = next;
	}
}

//Gets the struct member values
void list::get_info(food_cart & info)
{
	char temp_desc[DESC] {'\0'};
	int input_length {0};

	cout << "Enter the name of the food cart (50 character limit): ";
	cin.get(info.name, NAME, '\n');
	cin.ignore(100, '\n');

	cout << "Enter the best food from this cart (50 character limit): ";
	cin.get(info.fav, FAV, '\n');
	cin.ignore(100, '\n');

	cout << "Enter the price of this item: $";
	cin >> info.cost;
	cin.ignore(100, '\n');

	cout << "Enter a description of this item (100 character limit): ";
	cin.get(temp_desc, DESC, '\n');
	cin.ignore(100, '\n');
	
	cout << "Enter the spiciness of this food on an integer scale of 0-10: ";
        cin >> info.spicy;
        cin.ignore(100, '\n');

	//Finds the size for dynamic allocation
	input_length = strlen(temp_desc);
	info.desc = new char[input_length];
	strcpy(info.desc, temp_desc);
}


//Displays the information
void list::display()
{
	node * current = head;
	while(current)
	{
		cout << "name: " << current -> data.name << '|'
		     << " favorite item: " << current -> data.fav << '|'
		     << " cost: $" << current -> data.cost << '|'
		     << " spiciness: " << current -> data.spicy << '|' << endl
		     << "description: " << current -> data.desc << endl
		     << "----------------------------------------------------------------------\n";
		current = current -> next;
	}
}

//Adds the data to the LLL
void list::add_info(food_cart & info)
{
	node * new_info = new node;
	new_info -> data = info;
	new_info -> next = head;
	head = new_info;
}


//Gets a choice from the menu
char list::get_menu()
{
	char menu {'\0'};
	cout << "Welcome to your food cart list! Enter information about your favorite food carts!"
	     << endl;
	cout << "\n[a] Add an entry\n[b] Display all\n[x] Exit" << endl;
	cout << "Enter an option: ";
	
	cin >> menu;
	cin.ignore(100, '\n');	
	
	menu = tolower(menu);
	
	return menu;
}		
