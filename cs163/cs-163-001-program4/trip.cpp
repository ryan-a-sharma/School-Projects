#include "tree.h"
using namespace std;


trip::trip()
{
	loc = nullptr;
	area = nullptr;
	act = nullptr;
	time = nullptr;
	travel_type = nullptr;
	reqs = nullptr;
}

trip::~trip()
{
	if(loc && area && act && time && travel_type && reqs)
	{
		delete []loc;
		delete []area;
		delete []act;
		delete []time;
		delete []travel_type;
		delete []reqs;
	}
}


//deletes a trip
int trip::remove()
{
	if(loc && area && act && time && travel_type && reqs)
	{
		delete []loc;
		delete []area;
		delete []act;
		delete []time;
		delete []travel_type;
		delete []reqs;
		
		return 1;
	}
	
	return 0;
}

int trip::add_trip(char *aloc, char *aarea, char *aact, char *atime, char *atravel_type, char *areqs)
{
	remove();
	loc = new char[strlen(aloc) + 1];
	strcpy (loc, aloc);

	area = new char[strlen(aarea) + 1];
	strcpy (area, aarea);
	
	act = new char[strlen(aact) + 1];
	strcpy (act, aact);
	
	time = new char[strlen(atime) + 1];
	strcpy (time, atime);
	
	travel_type = new char[strlen(atravel_type) + 1];
	strcpy (travel_type, atravel_type);
	
	reqs = new char[strlen(areqs) + 1];
	strcpy (reqs, areqs);

		
	//cout << loc << dlm << loc << dlm << act << dlm << time << dlm << travel_type << dlm << reqs << endl;
	
	return 1;
}


//Copies a trip to a new trip
int trip::copy_trip(trip &new_trip)
{
	if(!(new_trip.loc && new_trip.area && new_trip.act && new_trip.time && new_trip.travel_type && new_trip.reqs))
		return 0;
		
	add_trip(new_trip.loc, new_trip.area, new_trip.act, new_trip.time, new_trip.travel_type, new_trip.reqs);
	return 1;		
}


//Displays the current trip
int trip::show_trip()
{

	if(strlen(loc) && strlen(area) && strlen(act) && strlen(time) && strlen(travel_type) && strlen(reqs))
	{	
		cout << loc << dlm << area << dlm << act << dlm << time << dlm << travel_type << dlm << reqs << endl;
		return 1;
	}

	return 0;
}


//compares the areaations against user input
int trip::loc_cmp(char *to_find) {return strcmp(loc, to_find);}


//compares the areaations against user input
int trip::act_cmp(char *to_find) {return strcmp(act, to_find);}
