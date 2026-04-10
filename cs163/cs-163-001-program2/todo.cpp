#include "binder.h"
using namespace std;

//Memeber body functions
//This manages the list class. It includes a constructor and destructor
//create, which will be passed in the data members for a list type
//and copy, which will specify the destination of the list class that is 
//being created


//Constructor
todo::todo()
{
	name = nullptr;
	desc = nullptr;
	link = nullptr;
	eta = nullptr;
}


//Destructor
todo::~todo()
{
	if(name && desc && link && eta)	
	{
		delete []name;
		delete []desc;
		delete []link;
		delete []eta;
	}
}

//Creates a list element
int todo::create(char new_name[], char new_desc[], char new_link[], char new_eta[])
{
	name = new char [strlen(new_name) + 1];
	desc = new char [strlen(new_desc) + 1];
	link = new char [strlen(new_link) + 1];
	eta = new char [strlen(new_eta) + 1];


	strcpy(name,new_name);
	strcpy(desc,new_desc);
	strcpy(link,new_link);
	strcpy(eta, new_eta);

	return 1;
}


int todo::copy(const todo & new_list)
{
	create(new_list.name, new_list.desc, new_list.link, new_list.eta);

	return 1;
}


int todo::display()
{

	cout << name << ":\t" << desc << "\n" << link
		<< "\teta:" << eta << endl;	
	cout << "----------------------------------\n";
	return 1;
}
