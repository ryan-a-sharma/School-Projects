#include <iostream>
#include <cstring>
using namespace std;

const int NAME = 41;
const int LOC = 41;
const int REC = 61;

struct stored						//Stores the activities that are obtained
{						
	char name[NAME];                //Store the name of the activity
        char location[LOC];             //Location of activity
        int difficulty;                 //Level of difficulty (1-10)
        char recommend[REC];            //Recommeneded items to bring
        int day;                        //What day the activity will take place	
};
	
class activity
{
	public:
		activity();				//Constructor
		void new_activity(stored[], int &, int);	//Creates a new activity
		void display(stored[], int);		//Displays all of the items
		void find_difficulty(stored[], int);	//Promts the user to enter a difficulty
							//and all matching levels are shown
		int get_num_activities();		//Gets the number of activities
		char do_menu();				//Prints a menu and gets a choice
		~activity();				//Destructor
	
	private:
		char name[NAME];                //Store the name of the activity
        	char location[LOC];             //Location of activity
        	int difficulty;                 //Level of difficulty (1-10)
        	char recommend[REC];            //Recommeneded items to bring
        	int day;                        //What day the activity will take place
		int size;			//Size of created dynamic array
		int capacity;			//Nuber of items entered
		stored * items;			//Pointer to the struct
};
