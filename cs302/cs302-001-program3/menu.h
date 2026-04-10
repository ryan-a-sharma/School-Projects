//menu.h
#pragma once
#include <iostream>
using namespace std;

//Ryan Sharma 
//CS 302
//Program 3
/**************************************************************************************************
A template menu interface that just keeps main a bit cleaner. This includes the c++ code to limit
the number of files needed.
**************************************************************************************************/
//Information about the program
void about()
{
        cout << "this program will store your animals in a sorted order\nchoose an option from the \n";
}


//Menu interface
void main_menu(char & opt)
{
        cout << "==========\n[ a ] new animal\n[ b ] remove animal\n[ c ] display all animal\n[ d ] remove all animals\n"
        << "[ e ] teach dog tricks\n[ f ] is my cat home?\n[ g ] fly monster!\n[ h ] animal checkup\n[ i ] about\n[ ! ] exit\n==========\n\nenter an action: ";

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

//gets a float value
void get_float(const string & prompt, float & input)
{
        cout << prompt;
	cin >> input;
        cin.ignore(100, '\n');
}

//gets a yes or no
bool get_yn(const string & prompt)
{
	char opt {'\0'};
	
	while(tolower(opt) != 'y' && tolower(opt) != 'n')
	{
		cout << prompt;
		cin >> opt;
		cin.ignore(100, '\n');
	}
	
	if (opt == 'y')
		return true;
	
	return false;
}


//Actor menu
void animal_menu(char & opt)
{
	cout << "==========\n[ a ] dog\n[ b ] cat\n[ c ] monster\n[ ! ] return\n==========\n\nenter an action: ";
        cin >> opt;
        opt = tolower(opt);
        cin.ignore(100, '\n');
}
