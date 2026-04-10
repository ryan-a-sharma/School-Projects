/**************************************************************************************************
* Ryan Sharma
* CS 162
* Program #3 | P03.cpp
*
* This program will read in an input from the user (with an arbitrary character limit of 250) and
* find the words 'a', 'the', and 'and' and remove those words to shorten the length of the input.
* Since the goal of this program is to remove unnecessary words and characters to maximize the
* chance of meeting a word limit, it will also remove unnecessary spaces (ie. "  " becomes " ")
*
**************************************************************************************************/

#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
using namespace std;

const int SIZE {51};		// Maximum character input size
const int NUM_ITEMS {10};	// Number of items in the array of structs

struct info			//Information about the celebrity and item (time, character, celebrity, event)
{
	char event[SIZE] {};
	char celebrity[SIZE] {};
	char fanFav[SIZE] {};
};

void getInfo(info []);
void writeOut(info []);

int main()
{
	info item[NUM_ITEMS] {};

	getInfo(item);
	writeOut(item);
}


//Gets the item information
void getInfo(info item [])
{
	int i {0};
	
	cout << "Enter the item slot to save to (integers 1-10): ";
        cin >> i;
        cin.ignore(100, '\n');
	while(i < 1 || i > NUM_ITEMS)
	{
		cout << "\nInput was out of range." << endl;
		cout << "Enter the item slot to save to: ";
		cin >> i;
		cin.ignore(100, '\n');
	}
	--i;
	cout << "Enter the name of the event: ";
	cin.get(item[i].event, SIZE, '\n');
	cin.ignore(100, '\n');

	cout << "Enter the name of the celebrity: ";
        cin.get(item[i].celebrity, SIZE, '\n');
        cin.ignore(100, '\n');

	cout << "Enter the name of the fan favorite: ";
        cin.get(item[i].fanFav, SIZE, '\n');
        cin.ignore(100, '\n');
}


//Writes out the information of the items to an external file
void writeOut(info item [])
{
	ofstream fileOut;
	fileOut.open("items.txt");
	if (fileOut)
	{
		for (int i = 0; i < NUM_ITEMS; ++i)
		{
			fileOut << item[i].event << " | ";
			fileOut << item[i].celebrity << " | ";
			fileOut << item[i].fanFav << " |\n";
		}
	}

	fileOut.close();
	fileOut.clear();
}
