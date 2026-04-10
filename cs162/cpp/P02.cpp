/**************************************************************************************************
* Ryan Sharma
* CS 162
* Program #2 | Progress check #1 (P02.cpp)
* 
* This program will read in an input from the user (with an arbitrary character limit of 250) and 
* find the words 'a', 'the', and 'and' and remove those words to shorten the length of the input.
* Since the goal of this program is to remove unnecessary words and characters to maximize the
* chance of meeting a word limit, it will also remove unnecessary spaces (ie. "  " becomes " ")
*
**************************************************************************************************/

#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

const int SIZE {251};			//Character limit for arrays

void printWelcome();
void getUserPar(char[], int);
void removeWords(char[]);
void removePun(char[]);

char getYesNo();

int getInteger();
int calcWordCount(char[], int);

int main()
{
	char userPar[SIZE];		//User's input character array before modification
	char newPar[SIZE];		//Array containing the modified paragraph
	char choice {'\0'};		//User's choice for looping the program
	int wordLimit {0};		//Word limit for the paragraph
	int wordCount {0}; 		//Variable to store the word count
	
	printWelcome();
	
	while (choice != 'n')
	{
		//Gets word limit from user
		cout << "Enter a desired word limit (recommended up to 45 words): ";
		wordLimit = getInteger();
		system("clear");
		cout << "Word limit set to " << wordLimit;
		
		//Gets the paragraph from the user
		getUserPar(userPar, wordLimit);	
		strcpy(newPar, userPar);
		wordCount = calcWordCount(newPar, wordLimit);
		if (wordCount < wordLimit)
		{
			cout << "\nNo further action is necassary.\nProceed with shortening anyways?"
        	             << "\n(y/n): ";
			choice = getYesNo();
		}
		if (choice != 'n')
		{
			//Removes extra punctuation and words 
			cout << "Your current word count is: " << wordCount;	
			removePun(newPar);
			removeWords(newPar);
			cout << "\nYour original paragraph was: " << userPar << endl;
			cout << "\nYour shortened par is: " << newPar;
			wordCount = calcWordCount(newPar, wordLimit);
			cout << " (" << wordCount << " words)";
			
			//Determines if shortening was sucessfull
			if (wordCount > wordLimit)
			{
				cout << "\nWord limit not met :("
				     << "\nTry to manually shorten your text.";
			}	
			//Loops the program
			cout << "\nShorten another paragraph? \n(y/n): ";
			choice = getYesNo();
		}		
	}
	return 0;
}


//Prints a welcome message informing the user of all limits and how the program works
void printWelcome()
{
	cout << "This program will shorten your writing by removing unneeded words. "
	     << "Be careful though, there is a 250 character limit." << endl;
}


//Gets a valid integer
int getInteger()
{
	int num {0};
	cin >> num;
	while(cin.peek() != '\n')
	{	
		cin.clear();
		cin.ignore(100, '\n');
		cout << "Error: invalid input.\nEnter an integer in this field: ";
		cin >> num;
	}
	cin.get();
	return num;
}


//Gets either a 'y' or a 'n'
char getYesNo()
{
        char ch {'\0'};
        cin >> ch;
	ch = tolower(ch);
        while(cin.peek() != '\n' || (ch != 'n' && ch != 'y'))
        {
		cin.clear();
                cin.ignore(100, '\n');
                cout << "Error: invalid input.\nEnter (y/n) in this field: ";
		cin >> ch;
        }
	cin.get();
        return ch;
}


//Promts the user to enter their paragraph
void getUserPar(char userPar[], int wordLimit)
{
	char choice {'\0'};
	char length {'0'};
	while (choice != 'y')	
	{
		cout << "\nEnter your paragraph (up to 250 characters and or " << wordLimit 
		     << " words): ";
		cin.get(userPar, SIZE, '\n');
		length = strlen(userPar);
		cin.ignore(100, '\n');
		cout << "You entered: \n" << userPar << "\nWas that correct?\n(y/n): ";
		choice = getYesNo();
	}
}

//determines if the paragraph is over the word limit
int calcWordCount(char newPar[], int wordLimit)
{
	int wordCount {0};		//Stores the word count
	for (int i = 0; i < SIZE; ++i)
	{
		//Checks if a character proceeding a letter is a space or punctuation
		//other than an apostrophe
		if (isalnum(newPar[i]) && !isalnum(newPar[i + 1]) && newPar[i + 1] != '\'')
		{
			++wordCount;		//Increments word count
		}
	}
	return wordCount;
}


//removes the extra punctuation ie: he     ran!!! --> he ran! 
void removePun(char newPar[])
{
	for (int i = 0; i < SIZE; ++i)
	{
		if ((newPar[i] == ' ' && newPar[i + 1] == ' ')
		   ||(ispunct(newPar[i]) && newPar[i + 1] == newPar[i]))
		{
			for (int o = i; o < SIZE; ++o)
			{
				newPar[o] = newPar[o + 1];
			}
			--i;
		}
	}
}


//removes the words 'a', 'and', and 'the'
void removeWords (char newPar[])
{
	for (int i = 0; i < SIZE; ++i)
	{
		if (tolower(newPar[i]) == 'a' && !isalnum(newPar[i - 1]) 
				 	      && !isalnum(newPar[i + 1]))
		{	
			if (newPar[i - 1] == '-')
			{
				for (int o = i; o < SIZE - 1; ++o)
				{
					newPar[o - 1] = newPar[o + 1];
				}
			newPar[i - 1] = '-';
			}
			else
			{
				for (int o = i; o < SIZE - 1; ++o)
                                {
                                        newPar[o - 1] = newPar[o + 1];
                                }
			}
			newPar[SIZE - 1] = {'\0'};
			--i;
		}
		else if (tolower(newPar[i]) == 'a' && tolower(newPar[i + 1]) == 'n' 
			&& tolower(newPar[i + 2]) == 'd' 
			&& !isalnum(newPar[i - 1]) 
			&& !isalnum(newPar[i + 3]))
		{
			newPar[i + 3] = '-';
			if (newPar[i - 1] = '-')
			{
				for (int o = i; o < SIZE - 3; ++o)
                        	{
                                	newPar[o - 1] = newPar[o + 3];
                       		}
			newPar[i - 1] = '-';
			}
			else
			{
				for (int o = i; o < SIZE - 3; ++o)
                        	{
                        		newPar[o - 1] = newPar[o + 3];
                        	}
			}
			newPar[SIZE - 3] = {'\0'};
			newPar[SIZE - 2] = {'\0'};
			newPar[SIZE - 1] = {'\0'};
			--i;
		}
		else if (tolower(newPar[i]) == 't' && tolower(newPar[i + 1]) == 'h'
                        && tolower(newPar[i + 2]) == 'e' 
			&& !isalnum(newPar[i - 1])
                        && !isalnum(newPar[i + 3]))
                {
			if (newPar[i - 1] = '-')
                        {
                                for (int o = i; o < SIZE - 3; ++o)
                                {
                                        newPar[o - 1] = newPar[o + 3];
                                }
                        newPar[i - 1] = '-';
                        }
                        else
                        {
                                for (int o = i; o < SIZE - 3; ++o)
                                {
                                        newPar[o - 1] = newPar[o + 3];
                                }
                        }
                        newPar[SIZE - 3] = {'\0'};
                        newPar[SIZE - 2] = {'\0'};
                        newPar[SIZE - 1] = {'\0'};
			--i;
                }
	}

}
