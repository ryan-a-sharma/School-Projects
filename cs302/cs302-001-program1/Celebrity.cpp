//Celebrity.cpp
#include "Celebrity.h"
using namespace std;

/******************************************************************************
This is the cpp file that will implement the core heirachies. Some classes
(the ones derived from Celebrity) have a display function, as well as an
is_name function. Those functions will call the base class instance of it, and
possibly more.

note:	review all error handling via the throw calls...
	Also check the copy constructors are implemented correctly and that
	initialization lists are used appropriately
******************************************************************************/

//------------------------Celebrity----------------------------------

Celebrity::Celebrity(): name(nullptr)
{}

Celebrity::Celebrity(const string & mk_name)
{
	if(mk_name.empty())
		name = nullptr;
	else
	{
		name = new char[mk_name.size() + 1];
		strcpy(name, mk_name.c_str());
	}
}


Celebrity::Celebrity(const Celebrity & src): name(nullptr)
{
	if(name)
		delete [] name;

	name = new char[strlen(src.name) + 1];
	strcpy(name, src.name);	
}


Celebrity & Celebrity::operator=(const Celebrity & src)
{
	if(this == &src)
		return * this;

	if(name)
		delete [] name;

	name = new char[strlen(src.name) + 1];
	strcpy(name, src.name);
	
	return * this;
}


int Celebrity::set_name(const string & mk_name)
{
	if(name)
		delete [] name;

	if(mk_name.empty())
	{
		name = nullptr;
		return 0;
	}

	strcpy(name, mk_name.c_str());
	return 1;	
}


int Celebrity::display() const
{
	if(name)
	{
		cout << "name: " << name << endl;
		return 1;
	}
	
	return 0;
}


bool Celebrity::is_name(const string & key) const
{
	return strcmp(name, key.c_str()) == 0;
}


bool Celebrity::has_name() const
{
	if(name)
		return true;
	return false;
}

/*
string Celebrity::get_name() const
{
	string my_name = name;
	return my_name;
}
*/

Celebrity::~Celebrity()
{
	if(name)
		delete [] name;
	name = nullptr;
}
//end Celebrity methods
//-----------------------------------------------------------------------------

//========================== End Celebrity.cpp ================================
