#include <iostream>
using namespace std;


//Information about the program
void client_about()
{	
	cout << "This program takes input from a text file named <trips.txt>\nPlease create this file before running, and input"
		<< " data in the format city|country|attraction|season|method of travel|additional requirements\n\n";
	return;
}


//Menu interface
void get_menu(char &opt)
{
	cout << "\n{ a } add a trip\n{ b } load trips.txt\n{ c } display all trips\n{ d } display trip by location name\n"
		<< "{ e } retrieve trip\n{ f } remove trip\n{ g } display trips by attraction\n{ h } table ADT stats\n"
		<< "\n{ i } about\n{ ! } exit\n\nenter an action: ";
	
	cin >> opt;
	opt = tolower(opt);
	cin.ignore(100, '\n');
}


//Gets the feilds for a trip
void get_trip(char asub_loc[], char aloc[], char aact[], char atime[], char atravel_type[], char areqs[])
{
	cout << "name: ";
	cin.get(asub_loc, SIZE, '\n');
	cin.ignore(100, '\n');	

	cout << "state, country: ";
	cin.get(aloc, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "best attractions: ";
	cin.get(aact, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "best time of year: ";
	cin.get(atime, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "how to get there: ";
	cin.get(atravel_type, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "additional requirements: ";
	cin.get(areqs, SIZE, '\n');
	cin.ignore(100, '\n');
}


//Gets a char array
void get_input(char input[], int opt)
{
	if(!opt)
		cout << "enter name (of location) to find: ";
	else cout << "enter attraction to find: ";
	cin.get(input, SIZE, '\n');
	cin.ignore(100, '\n');
}
