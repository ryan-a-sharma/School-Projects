//Activity.h
#pragma once
#include <iostream>
#include <cstring>
#include <string>
#include <array>
#include <list>

using std::string;
using std::array;
using std::list;
using std::istream;
using std::ostream;

const int MAX = 100;

/**************************************************************************************************
Activity.h has the activity core hierachy. There are three actvity types: Tour, Game, and Party
Each of these inherit from Activity, which has a char * describing the weather requirements of the
activity. These also have their own set of operators which have been overloeaded. These operators
will help the client interact with them and are further describeed in Actvity.cpp. class Tour has a
char * of the location of the tour, class Game has an array of string for the players playing that
are playing the game, as well as an int that will be used to determine the difficulty of the game. 
Party has a string indicating the main activity in that party, and a list of string keeping track
of the guests at the party.
**************************************************************************************************/

class Activity
{
	public:
		Activity();
		Activity(const char *);
		Activity(const Activity &);
		Activity & operator = (const Activity &);
		friend ostream & operator << (ostream &, const Activity &);
		friend istream & operator >> (istream &, Activity &);	//not needed
		~Activity();
	
	protected:
		char * weather;
};


class Tour: public Activity
{
	public:	
		Tour();
		Tour(const char *, const char *);
		Tour(const Tour & src);
		Tour & operator = (const Tour &);
		~Tour();

		void set_location(const string &);

		//I/O for the Tour
		friend ostream & operator << (ostream &, const Tour &);
		friend istream & operator >> (istream &, Tour &);

		//Determines if the tour is the same as another tour location
		bool operator == (const Tour &) const;
		bool operator == (const char *) const;
		bool operator != (const Tour &) const;
		bool operator != (const char *) const;
	
	private:
		char * location;
		//float cost;
};


class Game: public Activity
{
	public:
		Game();
		Game(const Game &);
		Game(const char *, const array <string, 10> &);
		void play();

		//I/O for the Game
		friend ostream & operator << (ostream &, const Game &);
		friend istream & operator >> (istream &, Game &);

		Game & operator = (const Game &);

		//The + operator will allow you to add a player, or increase difficulty
		friend Game operator + (const Game &, const string &);
		friend Game operator + (const string &, const Game &);
		//friend Game operator + (const Game &, const int);
		//friend Game operator + (const int, const Game &);
	
		//The += operator updates the current object
		Game & operator += (const string &);
		//Game & operator += (const int);
		
		//The - operator will allow you to remove a player, or decrease difficulty
		friend Game operator - (const Game &, const string &);
		//friend Game operator - (const string &, const Game &);
		//friend Game operator - (const Game &, const int);
		//friend Game operator - (const int, const Game &);
	
		//The -= operator updates the current object
		//Game & operator -= (const Game &);
		Game & operator -= (const string &);
		//Game & operator -= (const int);

		//Determines if a player is or isnt in a game
		bool operator == (const string &) const;
		bool operator != (const string &) const;
	
		//Determines the relation of number of players in a game
		bool operator == (const Game &) const;
		bool operator != (const Game &) const;
		bool operator < (const Game &) const;
		bool operator > (const Game &) const;
		bool operator <= (const Game &) const;
		bool operator >= (const Game &) const;
		
		//Determines the relation of the Game's difficulty
		//This works, but there was no use for difficulty
		/*
		bool operator == (const  int) const;
		bool operator != (const  int) const;
		bool operator < (const  int) const;
		bool operator > (const  int) const;
		bool operator <= (const  int) const;
		bool operator >= (const  int) const;
		*/

		Game & operator ++();	//Increases difficulty by one
		Game & operator --();	//Decreases difficulty by one
		Game & operator ++(int);	//Increases difficulty by one
		Game & operator --(int);	//Decreases difficulty by one
			
	
	private:
		//int difficulty;
		array <string, 10> players;
		int state;
		int door;
};


class Party: public Activity
{
	public:
		Party();
		Party(const char *, const string &, list <string> &);

		void set_event(const string &);
			
		//I/O for the Tour
		friend ostream & operator << (ostream &, const Party &);
		friend istream & operator >> (istream &, Party &);

		//Adds guests 
		Party & operator = (const Party &);
		friend Party operator + (const Party &, const Party &);
		friend Party operator + (const Party &, const string &);
		friend Party operator + (const string &, const Party &);

		Party & operator += (const Party &);
		Party & operator += (const string &);
		
		//Removes guests
		friend Party operator - (const Party &, const string &);
		
		Party & operator -= (const Party &);
		Party & operator -= (const string &);

		//Compares events
		bool operator == (const Party &) const;
		bool operator != (const Party &) const;
		
		//Compares events (string)
		bool operator == (const string &) const;
		bool operator != (const string &) const;
		
		//compares guest list size
		bool operator == (const size_t) const;
		bool operator != (const size_t) const;
		bool operator < (const size_t) const;
		bool operator > (const size_t) const;
		bool operator <= (const size_t) const;
		bool operator >= (const size_t) const;

	private:
		string event;
		list <string> guests;
		//bool changes_only
};
