//exceptions.h
#pragma once
#include <string>
using std::string;
using std::to_string;
//Ryan Sharma 
//CS 302
//Program 3
/**************************************************************************************************
this header file with a struct was done as a little experiement by me, just to test to different
ways I could handle an error
**************************************************************************************************/


struct non_int_err
{
	string exception_message = "expected a number for this field\n";
};


