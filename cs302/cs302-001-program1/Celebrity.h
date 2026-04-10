//Celebrity.h
#pragma once
#include <iostream>
#include <cstring>
#include <string>
#include <list>

using std::string;

/**************************************************************************************************
This file is dedicated to defining the celebrity class, which has a char * name. The function has
a basic display, compare, and set function, as well as a copy constructor and assignement operator
**************************************************************************************************/

class Celebrity
{
	public:
		Celebrity();
		Celebrity(const string & mk_name);
		int set_name(const string & mk_name);
		int display() const;
		bool is_name(const string & key) const;
		bool has_name() const;
		string get_name() const;
		Celebrity(const Celebrity & src);		//review
		Celebrity & operator=(const Celebrity & src);	//review
		~Celebrity();

	private:
		char * name;
};
