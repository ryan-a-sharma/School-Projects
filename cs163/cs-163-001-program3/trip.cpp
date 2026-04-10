#include "program3.h"
using namespace std;


trip::trip()
{
	sub_loc = nullptr;
	loc = nullptr;
	act = nullptr;
	time = nullptr;
	travel_type = nullptr;
	reqs = nullptr;
}

trip::~trip()
{
	if(sub_loc && loc && act && time && travel_type && reqs)
	{
		delete []sub_loc;
		delete []loc;
		delete []act;
		delete []time;
		delete []travel_type;
		delete []reqs;
	}
}


//deletes a trip
int trip::remove()
{
	if(sub_loc && loc && act && time && travel_type && reqs)
	{
		delete []sub_loc;
		delete []loc;
		delete []act;
		delete []time;
		delete []travel_type;
		delete []reqs;
		
		return 1;
	}
	
	return 0;
}

int trip::add_trip(char *asub_loc, char *aloc, char *aact, char *atime, char *atravel_type, char *areqs)
{
	remove();
	sub_loc = new char[strlen(asub_loc) + 1];
	strcpy (sub_loc, asub_loc);

	loc = new char[strlen(aloc) + 1];
	strcpy (loc, aloc);
	
	act = new char[strlen(aact) + 1];
	strcpy (act, aact);
	
	time = new char[strlen(atime) + 1];
	strcpy (time, atime);
	
	travel_type = new char[strlen(atravel_type) + 1];
	strcpy (travel_type, atravel_type);
	
	reqs = new char[strlen(areqs) + 1];
	strcpy (reqs, areqs);

		
	//cout << sub_loc << dlm << loc << dlm << act << dlm << time << dlm << travel_type << dlm << reqs << endl;
	
	return 1;
}


//Copies a trip to a new trip
int trip::copy_trip(trip &new_trip)
{
	if(!(new_trip.sub_loc&& new_trip.loc&& new_trip.act&& new_trip.time&& new_trip.travel_type&& new_trip.reqs))
		return 0;
		
	add_trip(new_trip.sub_loc, new_trip.loc, new_trip.act, new_trip.time, new_trip.travel_type, new_trip.reqs);
	return 1;		
}


//Displays the current trip
int trip::show_trip()
{

	if(strlen(sub_loc) && strlen(loc) && strlen(act) && strlen(time) && strlen(travel_type) && strlen(reqs))
	{	
		cout << sub_loc << dlm << loc << dlm << act << dlm << time << dlm << travel_type << dlm << reqs << endl;
		return 1;
	}
	return 0;
}


//compares the locations against user input
int trip::sub_loc_cmp(char *to_find)
{
	if(strcmp(sub_loc, to_find) == 0) 
		return 1;
	return 0;
}


//compares the locations against user input
int trip::act_cmp(char *to_find)
{
	if(strcmp(act, to_find) == 0) 
		return 1;
	return 0;
}
