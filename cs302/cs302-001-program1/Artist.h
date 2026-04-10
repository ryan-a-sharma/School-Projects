//Artist.h
#pragma once
#include "Celebrity.h"
#include <vector>

using std::vector;

/**************************************************************************************************
Artist is a class derived from celebrity, and has functions to display and set its data members
Artist vector HAS  a vector of artists, and has functions that utilize the STL's vector methods
**************************************************************************************************/

class Artist: public Celebrity
{
	public:
		Artist();
		Artist(const string & mk_name, const string & mk_charac, float mk_cost, bool mk_raffle);
		void set_charac(const string & mk_charac);
		void set_cost(float mk_cost);
		void do_raffle(bool mk_raffle);
		void display() const;

	private:
		string charac;
		float cost;
		bool raffle;
};


class ArtistVector
{
	public:
		ArtistVector();
		int rm_artist(const string & key);
		int rm_all();
		void mk_artist(const string & mk_name, const string & mk_charac, float mk_cost, bool mk_raffle);
		int display_all() const;
		bool find_artist(const string & key) const;
		int display_artist(const string & key) const;

	private:
		//int size;
		vector<Artist> artist_vector;

		int rm_artist(const string & key, unsigned int index);
		int display_all(unsigned int index) const;
		bool find_artist(const string & key, unsigned int index) const;
		int display_artist(const string & key, unsigned int index) const;
		
};
