//menu.h
#pragma once
#include <iostream>

using namespace std;

//Information about the program
void info()
{
        cout << "Take a tour, play a game, or host a party!\nSelect an option to start!\n";
}


//Menu interface
void main_menu(char & opt)
{
        cout << "====================\n[ a ] Tour\n[ b ] Game\n[ c ] Party\n"
                << "\n[ i ] About\n[ ! ] Exit\n====================\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//Gets a string
void get_string(const string & prompt, string & input)
{
        cout << prompt;
	cin >> input;
        cin.ignore(100, '\n');
}

void get_int(const string & prompt, int & input)
{
        cout << prompt;
	cin >> input;
        cin.ignore(100, '\n');
}

//gets a yes or no
bool get_yn(const string & prompt)
{
	char opt = '\0';
	
	while(opt != 'y' && opt != 'n')
	{
		cout << prompt << "\tenter y/n: ";
		cin >> opt;
		opt = tolower(opt);
		cin.ignore(100, '\n');
	}
	
	if(opt == 'y')
		return true;

	return false;
}

//Actor menu
void tour_menu(char & opt)
{
	cout << "====================\n[ a ] Add Tour Destination\n[ b ] Take Tour\n[ c ] Display Tour itenerary\n[ d ] Cancel Tour\n[ e ] Cancel all Tours"
		<< "\n[ ! ] Do something else\n====================\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//Movie menu
void game_menu(char & opt)
{
	cout << "====================\n[ a ] New Game\n[ b ] Display Game history\n[ c ] Display all Past games\n[ d ] clear history"
		<< "\n[ ! ] Do something else\n====================\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//Artist menu
void party_menu(char & opt)
{
	cout << "====================\n[ a ] Add Party\n[ b ] Party!\n[ c ] Party Agenda\n[ d ] Cancel Party\n[ e ] Cancel all Parties\n"
		<< "[ ! ] Do something else\n====================\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}
