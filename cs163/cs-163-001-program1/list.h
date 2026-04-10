#include <iostream>
#include <cstring>
using namespace std;
/*******************************************************************************
Ryan Sharma
cs 163-001 program #1
April 20, 2023
this program is to practice ADT's. We will be creating an ADT to manage a 
vacation / trip planner. The planner will keep track of the activities planned
as well as the day the activites will occur. There will also be a search feature
and various functions to manage the list (deleting/adding days)
********************************************************************************/
const int MAX = 101;

struct day
{
	char * name;
};

struct act	//act short for activity
{
	char * name;
	char * time;	//We expect this to be in 24 hour time 00:00 - 23:59
	char * loc;	//loc short for location
};


struct act_node
{
	act data;
	act_node * next;
};

struct day_node
{
	day data;
	day_node * next;
	act_node * a_head;	//a_ short for act
};

class list
{	
	public:
		list();
		int add_day(char new_day []);
		int show_days(void);
		int add_act(act & new_act, char act_day []);
		int show_day_acts(char day_name []);
		int del_day(char day_name []);	//del short for delete
		int find_act_day(char act_name[]);
		~list();	
	
	private:
		day_node * d_head;	//d_ short for day
		day_node * d_tail;
};

void use_menu(int & opt);
void clear(char []);
