#pragma once
#include <iostream>
using namespace std;

//Information about the program
void about()
{
        cout << "this program will help you plan your next trip to comic con!\nchoose an option from the menu to save information about your favorite celebrity!\n";
}


//Menu interface
void main_menu(char & opt)
{
        cout << "==========\n[ a ] actor menu\n[ b ] artist menu\n[ c ] content creator menu\n"
                << "\n[ i ] about\n[ ! ] exit\n==========\n\nenter an action: ";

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

void get_float(const string & prompt, float & input)
{
        cout << prompt;
	cin >> input;
        cin.ignore(100, '\n');
}

//gets a yes or no
bool get_yn(const string & prompt)
{
	char opt = '\0';
	
	while(tolower(opt) != 'y' && tolower(opt) != 'n')
	{
		cout << prompt << "\tenter y/n: ";
		cin >> opt;
		cin.ignore(100, '\n');
	}
	
	if (opt == 'y')
		return true;
	
	return false;
}


//Actor menu
void actor_menu(char & opt)
{
	cout << "==========\n[ a ] create new actor\n[ b ] display an actor\n[ c ] display all actors\n[ d ] remove an actor\n[ e ] remove all actors"
		<< "\n[ f ] movie menu\n[ ! ] main menu\n==========\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//Movie menu
void movie_menu(char & opt)
{
	cout << "==========\n[ a ] create new movie\n[ b ] display a movie\n[ c ] display all movies\n[ d ] remove a movie\n[ e ] remove all movies\n"
		<< "[ ! ] actor menu\n==========\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//Artist menu
void artist_menu(char & opt)
{
	cout << "==========\n[ a ] create new artist\n[ b ] display an artist\n[ c ] display all artists\n[ d ] remove an artist\n[ e ] remove all artists\n"
		<< "[ ! ] main menu\n==========\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}


//CCreator menu
void ccreator_menu(char & opt)
{
	cout << "==========\n[ a ] create new content creator\n[ b ] display a content creators\n"
		<< "[ c ] display all content creators\n[ d ] remove a content creator\n[ e ] remove all content creators\n[ ! ] main menu\n==========\n\nenter an action: ";

        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}
