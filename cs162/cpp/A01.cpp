//Ryan Sharma

//CS 162
//Program #1 (A01.cpp)
/* This program will calculate the rent of a mall space. The program will run
* while the user wants it to and will promt the user for the length, width, 
* popularity, nummber of months rented, if the space has walls, and base price
* of the space. Based on the fields, the program will calculate the total 
* rent of the space, and the monthly rent, and display the results
\*************************************************************************************************/
#include <iostream>
#include <iomanip>
using namespace std;

int getInt (int, int);
float getFloat (float, int);
char getChar ();
float calcTotalRent (float, float, float, int);

int main()
{	
	
	char choice {'\0'};		//Menu choice if user wants to continue
	char wallChoice {'\0'};		//Choice char if user wants walls y/n
	int length {0};			//Length of space 1-500
	int width {0};			//Width of space 1-500
	int months {0};			//Months rented integers 1-12
	int popularity {0};		//Level of foot traffic integers 0-100
	float price {0.00};		//Base price per square foot of space
	float discount {0.00};		//Variable for the discount
	float surcharge {0.00};		//Variable that represents surcharge
	float totalRent {0.00};		//Total rent per squarefoot (after surcharge, discount
					//and popularity adjustment

	//Fixes decimal places to two for standard currency format
	cout << fixed << setprecision(2);
	
	//Welcome message
	cout << "Welcome: This program will calculate the fee of renting a "
	     << "space within a mall.\nEnter the fields below to start." 
	     << endl;

	//While loops that runs the program until the user doesn't want to run
	//it anymore
	while(choice != 'N')
	{
		//Gets the length
		cout << "Enter the length of your space: ";
		length = getInt(1, 500);
		
		//Gets the width
		cout << "Enter the width of your space: ";
		width = getInt(1, 500);

		//Gets the duration of the rent, and only allows integers 1-12,
		//Updates discount accordingly
		cout << "Enter how long will rent this space in months (1-12): ";
		months = getInt(1, 12);
		if (months > 1 && months <= 4)
		{
			discount = 0.05;
		}
		else if (months > 4)
		{
			discount = 0.20;
		}

		//Prompts user for choice of walls or not and updates surcharge if y
		cout << "Do you want walls for the space? (enter 'y'/'n' 30% surcharge): "; 
		wallChoice = getChar();
		if (wallChoice == 'Y')
		{
			surcharge = 0.30;
		}

		//Gets the popularity of the space
		cout << "Enter the level of foot traffic in your area (scale 0-100): ";
		popularity = getInt(0, 100);

		//Gets the base price of the area
		cout << "Enter the expected base price per square foot: $";
		price = getFloat(0.01, 1000);

		//Prints out the results of the calculations
		totalRent = calcTotalRent(price, discount, surcharge, popularity);
		cout << "You will be charged $" << totalRent * width * length
		<< " per month for your area for " << months << " months.\n"
		<< "That is a total of $" << totalRent * width * length * months
	       	<< endl;

		//Asks the user if they would like to continue and updates choice accordingly
		cout << "\nWould you like to make another calculation? Enter 'y'/'n': ";
		choice = getChar();
		system("clear");
	}
	cout << "You've reached the end of this program.";
}


//Gets an integer input in a set range
int getInt (int min = 0, int max = 0)
{
	int fieldValue {0};	//Value that will be inputed by user
	cin >> fieldValue;
	while (fieldValue < min || fieldValue > max)
	{
		cout << "Error: invalid input. Input field must be an integer "
		     << min << " - " << max << "\nRe-enter field: ";
		cin.ignore(100, '\n');
		cin >> fieldValue;
	}
	return fieldValue;
}


//Gets a float input in a set range
float getFloat (float min = 0, int max = 0)
{
        float fieldValue {0.00};	//Value that will be entered by user
        cin >> fieldValue;
        while (fieldValue < min || fieldValue > max)
        {
                cout << "Error: invalid input. Input field must be an integer "
                     << min << " - " << max << "\nRe-enter field: ";
		cin.ignore(100, '\n');
                cin >> fieldValue;
        }
        return fieldValue;
}


//Gets a character input
char getChar()
{
	char ch {'\0'};		//Character that will be inputed by user
	cin >> ch;
	while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N')
	{
		cout << "Error: invalid input. Input field must be 'y' or 'n': ";
		cin >> ch;
	}
	return toupper(ch);	//Returns the capitalized value of the character
}


//Calculates the total rent by applying a surcharge and discount to the price, before
//finally adding the popularity adjustment
float calcTotalRent (float price, float discount, float surcharge, int popularity)
{
	float totalRent {0.00};
	totalRent = (price * (1 + surcharge - discount) + popularity);
	return totalRent;
}
