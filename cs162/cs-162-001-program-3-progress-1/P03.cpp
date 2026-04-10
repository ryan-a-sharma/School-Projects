/**************************************************************************************************
* Ryan Sharma
* CS 162
* Program #3 | P03.cpp
*
* This program will promt the user to select an option from a meu to plan their trip to comic-con
* The information entered by the user will be saved to an external ile that can be loaded 
* The event, celebrity, and character "fan favorite" will be stored, as well as the amount of time
* to be spent there.
*
**************************************************************************************************/

#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
using namespace std;

const int SIZE {51};		// Maximum character input size
const int MAX_ITEMS {10};	// Number of items in the array of structs

				//Information about the celebrity and item 
struct info			//(time, character, celebrity, event)
{
	char event[SIZE] {};
	char celebrity[SIZE] {};
	char fanFav[SIZE] {};
	int time {0}; 
};

void displayMenu(char &);
void get(info[], int);
void writeOut(info[], int);
void display(info[], int);
void loadIn(info[], int &);
void displayMatch(info[], int);
void lowerInput(char[]);
bool isYes();

int main()
{
	char menuChoice {'\0'};
	int numItems {0};
	info item[MAX_ITEMS] {};
	
	cout << "Welcome to your Comic-Con planner!" << endl;
	displayMenu(menuChoice);	
	
	while (menuChoice != 'e')
	{	
		
		if (menuChoice == 'a')
		{
			if (numItems < MAX_ITEMS)
			{
				get(item, numItems);
				writeOut(item, numItems);
				++numItems;
			}
			else
			{
				cout << "You have reached the maximum number "
				     << "of items that can be stored."
				     << "\nOverwrite a save slot to continue? ";
		   		
				if (isYes())
	     			{
					get(item, numItems);
					writeOut(item, numItems);
				}
			}							     
		}
		
		else if (menuChoice == 'b')
		{	
			display(item, numItems);
		}
		
		else if (menuChoice == 'c')
		{
			loadIn(item, numItems);
		}
		
		else if (menuChoice == 'd')
		{
			displayMatch(item, numItems);
		}

		displayMenu(menuChoice);
	}
}


//Prints the menu options
void displayMenu(char & menuChoice)
{
	cout << "\n[a] Add new item\n[b] Display all items\n[c] Load save file"
	     << "\n[d] Search\n[e] Quit";
        
	cout << "\nEnter a menu option: ";
	cin >> menuChoice;
        cin.ignore(100, '\n');
        menuChoice = tolower(menuChoice);
        
	system("clear");

	while (menuChoice < 'a' || menuChoice > 'e')
	{	
		cout << "Input was invalid. Try entering a letter a-d." << endl;
		
		cout << "\n[a] Add new item\n[b] Display all items"
		     << "\n[c] Load save file\n[d] Search\n[e] Quit";
		
		cout << "\nEnter a menu option: ";
		cin >> menuChoice;
		cin.ignore(100, '\n');
		menuChoice = tolower(menuChoice);
		
		system("clear");
	}
}


//Gets the item information
void get(info item[], int i)
{	
	if (i >= MAX_ITEMS)
	{
		display(item, i);
		
		cout << "Enter the save slot to be replaced: ";
		cin >> i;
	        cin.ignore(100, '\n');	
		while (i < 0 || i > MAX_ITEMS)
		{
			cout << "Input was invalid. " 
			     << "Try entering an integer 1-10." << endl;

			cin >> i;
			cout << "\nEnter a save slot 1-10: " << endl;
		}
	}	
	
	cout << "Enter the name of the event: ";
	cin.get(item[i].event, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "Enter the name of the celebrity: ";
        cin.get(item[i].celebrity, SIZE, '\n');
        cin.ignore(100, '\n');

	cout << "Enter the name of the fan favorite: ";
        cin.get(item[i].fanFav, SIZE, '\n');
        cin.ignore(100, '\n');
	
	cout << "Enter how much time to spend on this item (minutes): ";
	cin >> item[i].time;
	cin.ignore(100, '\n');
	
	//Validates input
	while (item[i].time < 1)
	{	
		cout << "Enter a time value above 0: ";
		cin >> item[i].time;
		cin.ignore(100, '\n');
	}

	lowerInput(item[i].event);
	lowerInput(item[i].celebrity);
	lowerInput(item[i].fanFav);
}


//Displays all of the information
void display(info item[], int numItems)
{
        for (int i = 0; i < numItems; ++i)
        {
                cout << "Event: " << item[i].event << '|';
                cout << "Celebrity: " << item[i].celebrity << '|';
                cout << "fan fav.: " << item[i].fanFav << '|';
		cout << "time: " << item[i].time << '\n';
        }
}


//Writes out the information of the items to an external file
void writeOut(info item[], int numItems)
{
	ofstream fileOut;
	fileOut.open("items.txt");
	if (fileOut)
	{
		for (int i = 0; i < numItems; ++i)
		{
			fileOut << item[i].event << '|';
			fileOut << item[i].celebrity << '|';
			fileOut << item[i].fanFav << '|';
			fileOut << item[i].time << '\n';
		}
	}

	fileOut.close();
	fileOut.clear();
}


//Loads infromation stored on the file already
void loadIn(info item[], int & i)
{
	ifstream fileIn;
	i = 0;
	bool if_fileIn = true;

	fileIn.open("items.txt");
	if (!fileIn)
	{
		if_fileIn = false;
	}
	
	fileIn.get(item[i].event, SIZE, '|');
	fileIn.ignore(100, '|');

	while (fileIn && !fileIn.eof() && if_fileIn != false)
	{
		fileIn.get(item[i].celebrity, SIZE, '|');
		fileIn.ignore(100, '|');
		fileIn.get(item[i].fanFav, SIZE);
		fileIn.ignore(100, '|');
		fileIn >> item[i].time;
		fileIn.ignore(100, '\n');
		
		++i;
		fileIn.get(item[i].event, SIZE, '|');
		fileIn.ignore(100, '|');
	}
	
	cout << "\nFile was loaded." << endl;
}


//Gets either a y or a n from the user as a choice
bool isYes()
{
	char yesNo {'\0'};
	
	cout << "\n(Enter y/n): ";
	cin >> yesNo;
	yesNo = tolower(yesNo);

	if (yesNo == 'y')
	{
		return true;
	}
	else if (yesNo != 'n')
	{
		cout << "Input was invalid. Try entering either a 'y' or 'n'";
		cout << "\n(Enter y/n): ";
        	cin >> yesNo;
	}

	return false;
}


//Lower cases a character array
void lowerInput(char array[])
{
	int numChars {0};
	numChars = strlen(array);
	for (int i = 0; i < numChars; ++i)
	{
		array[i] = tolower(array[i]);
	}
}


//Finds a match between keyword entered and string
void displayMatch(info item[], int numItems)
{
	system("clear");
	char menuChoice {'\0'};
	char search[SIZE] {};
	cout << "[a] Event\n[b] Celebrity\n[c] Fan Favorite" << endl;
	cout << "Enter field to search: ";
	cin >> menuChoice;
	menuChoice = tolower(menuChoice);
	cin.ignore(100, '\n');
	
	system("clear");

        while (menuChoice < 'a' || menuChoice > 'c')
        {
                cout << "Input was invalid. Try entering a letter a-c." << endl;
		
		cout << "[a] Event\n[b] Celebrity\n[c] Fan Favorite" << endl;
		cout << "Enter field to search: ";
        	cin >> menuChoice;
		
		menuChoice = tolower(menuChoice);
        	cin.ignore(100, '\n');
	}
	system("clear");
	if (menuChoice == 'a')
	{
		cout << "Enter the event to find: ";
		cin.get(search, SIZE, '\n');
		cin.ignore(100, '\n');
		
		cout << "Found these items..." << endl;
		lowerInput(search);
		for (int i = 0; i < numItems; ++i)
		{
			if (strcmp(search, item[i].event) == 0)
			{
				cout << item[i].event << '|';
                		cout << item[i].celebrity << '|';
                		cout << item[i].fanFav << '|';
				cout << item[i].time << '\n';
			}
		}
	}

	if (menuChoice == 'b')
        {
                cout << "Enter the event to find: ";
                cin.get(search, SIZE, '\n');
                cin.ignore(100, '\n');

                cout << "Found these items..." << endl;
                lowerInput(search);
                for (int i = 0; i < numItems; ++i)
                {
                        if (strcmp(search, item[i].celebrity) == 0)
                        {
                                cout << item[i].event << '|';
                                cout << item[i].celebrity << '|';
                                cout << item[i].fanFav << '|';
				cout << item[i].time << '\n';
                        }
                }
        }

	if (menuChoice == 'c')
        {
                cout << "Enter the event to find: ";
                cin.get(search, SIZE, '\n');
                cin.ignore(100, '\n');

                cout << "Found these items..." << endl;
                lowerInput(search);
                for (int i = 0; i < numItems; ++i)
                {
                        if (strcmp(search, item[i].fanFav) == 0)
                        {
                        	cout << item[i].event << '|';
                                cout << item[i].celebrity << '|';
                                cout << item[i].fanFav << '|';
				cout << item[i].time << '\n';	
                        }
                }
        }
} 
