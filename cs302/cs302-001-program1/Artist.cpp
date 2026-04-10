//Artist.cpp
#include "Artist.h"
using namespace std;

/******************************************************************************
This file manages all things Artist! Artist is a class derived from Celebrity
and has a bool indicating if a user is entering in a raffle, and a cost for
a raffle ticket, as well as a string charac, which is the character that is
being raffled away. The ArtistVector class HAS Artists, stored inside a 
vector, and has functions to perform vector functions.
******************************************************************************/

//--------------------------------Artist---------------------------------------

Artist::Artist(): Celebrity(""), cost(0.00), raffle(false) 
{}


Artist::Artist(const string & mk_name, const string & mk_charac, float mk_cost, bool mk_raffle):
	Celebrity(mk_name), charac(mk_charac), cost(mk_cost), raffle(mk_raffle)
{}


void Artist::set_charac(const string & mk_charac)
{
	charac = mk_charac;
}


void Artist::set_cost(float mk_cost)
{
	cost = mk_cost;
}


void Artist::do_raffle(bool mk_raffle)
{
	raffle = mk_raffle;
}


void Artist::display() const
{
	Celebrity::display();
	cout << "raffling a drawing of " << charac << " for $" << cost << "| you ARE ";
	if(!raffle) cout << "NOT ";
	cout << "entered in this raffle!\n\n";
}

/*
bool Artist::is_name(const string & key) const
{
	return Celebrity::is_name(key) == true;
}*/
//end Artist methods
//-----------------------------------------------------------------------------

//------------------------------ArtistVector-----------------------------------
ArtistVector::ArtistVector(){}


int ArtistVector::rm_artist(const string & key)
{
	if(artist_vector.empty())
		return 0;
	
	return rm_artist(key, 0);
}

int ArtistVector::rm_artist(const string & key, unsigned int index)
{
	if(index == artist_vector.size())
		return 0;
	
	if(artist_vector[index].is_name(key))
	{
		artist_vector.erase(artist_vector.begin() + index);
		return 1;
	}
	
	++index;
	return rm_artist(key, index);
}


int ArtistVector::rm_all()
{
	if(artist_vector.empty())
		return 0;
	
	int count = artist_vector.size();
	artist_vector.clear();
	return count;
}


void ArtistVector::mk_artist(const string & mk_name, const string & mk_charac, float mk_cost, bool mk_raffle)
{
	Artist mk_artist(mk_name, mk_charac, mk_cost, mk_raffle);
	artist_vector.push_back(mk_artist);
}


int ArtistVector::display_all() const
{
	if(artist_vector.empty())
		return 0;

	return display_all(0);
}

int ArtistVector::display_all(unsigned int index) const
{
	if(index == artist_vector.size())
		return 0;
	
	artist_vector[index].display();
	++index;
	return 1 + display_all(index);
}


bool ArtistVector::find_artist(const string & key) const
{
	if(artist_vector.empty())
		return 0;

	return find_artist(key, 0);
}

bool ArtistVector::find_artist(const string & key, unsigned int index) const
{
	if(index == artist_vector.size())
		return false;

	if(artist_vector[index].is_name(key))
		return true;
	
	++index;
	return find_artist(key, index);
}


int ArtistVector::display_artist(const string & key) const
{
	if(!find_artist(key))
		return 0;

	return display_artist(key, 0);
}

int ArtistVector::display_artist(const string & key, unsigned int index) const
{
	if(index == artist_vector.size())
		return 0;

	if(artist_vector[index].is_name(key))
	{
		artist_vector[index].display();
		++index;
		return 1 + display_artist(key, index);
	}
	
	++index;
	return display_artist(key, index);
}
//end ArtistVector methods
//-----------------------------------------------------------------------------

//=========================== End Artist.cpp ==================================
