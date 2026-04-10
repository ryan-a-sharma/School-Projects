#include <iostream>
using namespace std;
const int SIZE = 200;

//Information about the program
void client_about()
{	
	cout << "This program takes input from a user regarding an trip planner.\nThe user can store as many items as they want"
		<< " and also create a sort of dependency, or catogrization by simply inputing two items to connect\n\n";
}


//Menu interface
void get_menu(char &opt)
{
	cout << "\n{ a } Insert vertex\n{ b } Insert connection\n{ c } Display all\n"
		<< "\n{ i } about\n{ ! } exit\n\nenter an action: ";
	
	cin >> opt;
	opt = tolower(opt);
	cin.ignore(100, '\n');
}


//Gets a string
void get_input(char input[])
{
	cout << "enter a task in your plan: ";
	cin.get(input, SIZE, '\n');
	cin.ignore(100, '\n');
}

