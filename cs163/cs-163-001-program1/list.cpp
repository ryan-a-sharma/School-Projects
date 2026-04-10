#include "list.h"

//This cpp file will manage all of the list class functions
/*******************************************************************************
  Ryan Sharma
  cs 163-001 program #1
  April 20, 2023
  this program is to practice ADT's. We will be creating an ADT to manage a
  vacation / trip planner. The planner will keep track of the activities planned
  as well as the day the activites will occur. There will also be a search feature
  and various functions to manage the list (deleting/adding days)
 ********************************************************************************/

//Constructor
list::list()
{
	d_head = nullptr;
	d_tail = nullptr;
}
//Destructor
list::~list()
{
	day_node * d_del = d_head;
	while(d_del)
	{
		//Delete the act nodes first
		act_node * a_del = d_head -> a_head;
		while(a_del)
		{
			delete[] a_del -> data.name;
			delete[] a_del -> data.time;
			delete[] a_del -> data.time;
			act_node * a_next = a_del -> next;
			delete a_del;
			a_del = a_next;
		}

		//Then the day node
		delete[] d_del -> data.name;
		day_node * d_next = d_del -> next;
		delete d_del;
		d_del = d_next;
	}
}


//Adds a node to the day linear linked list (LLL)
int list::add_day(char new_day [])
{
	//If no days
	if(!d_head)
	{
		d_head = new day_node;
		d_head -> next = nullptr;
		d_head -> a_head = nullptr;

		//Store data into node	
		d_head -> data.name = new char[strlen(new_day) + 1];
		strcpy(d_head -> data.name, new_day);
		
		return 0;
	}	
	
	day_node * d_temp = d_head;
	
	while (d_temp)
	{
		if (strcmp(d_temp -> data.name, new_day) == 0)
		{
			return 1;
		}
		d_temp = d_temp -> next;
	}

	// Add new day
	day_node * d_new = new day_node;
	d_new -> data.name = new char[strlen(new_day) + 1];
	strcpy(d_new -> data.name, new_day);
	d_new -> a_head = nullptr;
	d_new -> next = d_head;
	d_head = d_new;
	return 0;
}


//Displays all of the days
int list::show_days()
{	
	//Empty list, return
	if(!d_head){return 1;}

	//Otherwise, go throught the list
		day_node * d_temp = d_head;
		while(d_temp)
		{	
			//Print the name of the day
			cout << d_temp -> data.name << ":\n"; 

			//Traverse the activities of the day
			act_node * a_temp = d_temp -> a_head;
			//If no activities, go to the next day
			if(!a_temp)
			{
				cout << "-no activities-";
			}

			else
			{
				while(a_temp)
				{
					cout << a_temp -> data.name << ", " << a_temp -> data.loc << " at "
						<< a_temp -> data.time << endl;
					a_temp = a_temp -> next;
				}

			}
			d_temp = d_temp -> next;
			//Seperating the days
			cout << "\n----------------------------------------------------------------------\n";
		}

	return 0;
}


//Adds an activity to a day
int list::add_act(act & new_act, char act_day [])
{
	if(!d_head){return 1;}

	//Finds the node of the day that the activity is being added to
	day_node * d_temp = d_head;
	while(d_temp && strcmp(d_temp -> data.name, act_day) != 0)
	{	
		d_temp = d_temp -> next;
	}

	if(!d_temp)
	{	
		return 1;
	}

	//If there are no activities in that day
	if(!d_temp -> a_head)
	{
		d_temp -> a_head = new act_node;
		d_temp -> a_head -> next = nullptr;
		//Adds the information to the node
		d_temp -> a_head -> data.name = new char[strlen(new_act.name) + 1];
		strcpy(d_temp -> a_head -> data.name , new_act.name);

		d_temp -> a_head -> data.time = new char[strlen(new_act.time) + 1];
		strcpy(d_temp -> a_head -> data.time , new_act.time);

		d_temp -> a_head -> data.loc = new char[strlen(new_act.loc) + 1];
		strcpy(d_temp -> a_head -> data.loc , new_act.loc);

		return 0;
	}

	else
	{
		//add the information
		act_node * a_new = new act_node;

		a_new -> data.name = new char[strlen(new_act.name) + 1];
		strcpy(a_new -> data.name , new_act.name);

		a_new -> data.time = new char[strlen(new_act.time) + 1];
		strcpy(a_new -> data.time , new_act.time );

		a_new -> data.loc = new char[strlen(new_act.loc) + 1];
		strcpy(a_new -> data.loc , new_act.loc);

		a_new -> next = d_temp -> a_head;
		d_temp -> a_head = a_new;

		return 0;
	}
}


//Displays all activities for a given day
int list::show_day_acts(char day_name [])
{
	day_node * d_temp = d_head;

	//If there is no days
	if(!d_temp){return 1;}

	//Finds the match for the day name
	while(d_temp)
	{
		//If there is a match...
		if(!strcmp(d_temp -> data.name, day_name))
		{	
			//Find the activities for that day, if none, return
			act_node * a_temp = d_temp -> a_head;
			if(!a_temp){return 1;}

			//Otherwise, display the activities
			else
			{
				while(a_temp)
				{
					cout << a_temp -> data.name << ", " << a_temp -> data.loc << " at "
						<< a_temp -> data.time << endl;
					a_temp = a_temp -> next;	

				}	
			}
		}

		//Test for the other nodes (theoretically this could be in the while condition)
		d_temp = d_temp -> next;

		//Return ifthere are no days that match the entry
		if(!d_temp){return 1;}
	}

	return 0;
}


//Removes a day from the list
int list::del_day(char day_name [])
{
	day_node * d_temp = d_head;
	//Case of empty list
	if(!d_temp){return 1;}

	day_node * d_temp_prev = nullptr;	//Keeps track of the node before d_temp to remove d_temp	

	//Case the node deleted is head
	if(!strcmp(d_temp -> data.name, day_name))
	{
		d_temp_prev = d_head;
		d_head = d_temp -> next;
		delete d_temp_prev;
		return 0;
	}

	while(d_temp && strcmp(d_temp -> data.name, day_name))
	{
		d_temp_prev = d_temp;
		d_temp = d_temp -> next;
	}

	//Node found, and deleted now...
	if(d_temp)
	{
		d_temp_prev -> next = d_temp -> next;
		delete d_temp;
		return 0;
	}

	//If this is returned, it is because nothing was found to be deleted
	return 1;
}


//Finds the day of the activity
int list::find_act_day(char act_name [])
{
	//Create means for traversal
	day_node * d_temp = d_head;
	if(!d_head){return 1;}

	//While there are days untraversed...
	while(d_temp)
	{
		//Compare the names of the days activites
		act_node * a_temp = d_temp -> a_head;
		while(a_temp)
		{
			if(!strcmp(a_temp -> data.name, act_name))
			{
				cout << d_temp -> data.name << ", at " << a_temp -> data.time << endl;
				return 0;
			}
			a_temp = a_temp -> next;
		}

		//Move to the next day
		d_temp = d_temp -> next;
	}

	//If this was returned, the activity searched for doesn't exist
	return 1;
}
