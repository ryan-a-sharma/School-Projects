#include "binder.h"
using namespace std;

//Memeber body functions
//This manages the binder class. It includes a constructor and destructor
//create, which will be passed in the data members for a binder type
//and copy, which will specify the destination of the binder class that is 
//being created


//Constructor
binder::binder()
{
	subject = nullptr;
	desc = nullptr;
	due_date = nullptr;
	bool status = false;
}


//Destructor
binder::~binder()
{
	if(subject && desc && due_date)
	{
		delete []subject;
		delete []desc;
		delete []due_date;
		delete bind_todo;
		subject = desc = due_date = nullptr;
	}
}


//Creates a binder element
int binder::create(char new_subject[], char new_desc[], char new_date[], bool new_status, queue &new_bind_todo)
{
	subject = new char[strlen(new_subject) + 1];
	strcpy(subject, new_subject);

	desc = new char[strlen(new_desc) + 1];
	strcpy(desc, new_desc);

	due_date = new char[strlen(new_date) + 1];
	strcpy(due_date, new_date);

	status = new_status;

	bind_todo = &new_bind_todo;
	
	return 1;
}


int binder::copy(binder & new_binder)
{
	create(new_binder.subject, new_binder.desc, new_binder.due_date, new_binder.status, *new_binder.bind_todo);

	return 1;
}


int binder::display()
{
	cout << "\n\n" << subject << "\t" << desc << "\t";
	if (status){cout << "complete" << endl;}
	else{cout << "in progress... due " << due_date << endl;}
	cout << "-------------------------------------------------------------\n";
		
	bind_todo -> display();

	return 1;
}
