//Activity.cpp
#include "Activity.h"
#include "Play.h"
using namespace std;


//------------------------------------------ Activity ---------------------------------------------

Activity::Activity(): weather(nullptr)
{}


Activity::Activity(const char * new_weather)
{
	if(!new_weather)
		weather = nullptr;
	else
	{
		weather = new char [strlen(new_weather) + 1];
		strcpy(weather, new_weather);
	}
}


Activity::Activity(const Activity & src)
{
	if(!src.weather)
		weather = nullptr;
	else
	{
		weather = new char [strlen(src.weather) + 1];
		strcpy(weather, src.weather);
	}
}


Activity & Activity::operator = (const Activity & src)
{
	if(this == &src)
		return * this;

	if(weather)
		delete [] weather;

	if(!src.weather)
	{
		weather = nullptr;
		return * this;
	}

	weather = new char [strlen(src.weather) + 1];
	strcpy(weather, src.weather);

	return * this;
}


ostream & operator << (ostream & out, const Activity & op1)
{
	out << "Weather: ";
	if(op1.weather) out << op1.weather;
	else out << "...";

	return out;
}

//used by the children, not in the client program
istream & operator >> (istream & in, Activity & op1)
{
	cout << "Weather: ";
	char weather_input[MAX];
	if(op1.weather)	delete [] op1.weather;
	in.get(weather_input, MAX, '\n');
	op1.weather = new char [strlen(weather_input) + 1];
	strcpy(op1.weather, weather_input);

	return in;
}


Activity::~Activity()
{
	if(weather)
		delete [] weather;

	weather = nullptr;
}

//-----------------------------------------------------------------------------------------------//

//-------------------------------------------- Tour ---------------------------------------------//

Tour::Tour(): Activity(), location(nullptr)
{}


Tour::Tour(const char * new_weather, const char * new_location): Activity(new_weather)
{
	location = new char [strlen(new_location) + 1];
	strcpy(location, new_location);
}


Tour::Tour(const Tour & src): Activity(src)
{
	//if(location) delete [] location;
	location = new char [strlen(src.location) + 1];
	strcpy(location, src.location);
}


void Tour::set_location(const string & key)
{
	if(location)
		delete [] location;

	location = new char[key.size() + 1];
	strcpy(location, key.c_str());
}


Tour & Tour::operator = (const Tour & src)
{
	if(this == &src)
		return * this;

	Activity::operator = (src);

	if(location)
		delete [] location;

	if(!src.location)
	{
		location = nullptr;
		return * this;
	}

	location = new char [strlen(src.location) + 1];
	strcpy(location, src.location);

	return * this;
}


Tour::~Tour()
{
	if(location)
		delete [] location;

	location = nullptr;
}


//I/O for the Tour
ostream & operator << (ostream & out, const Tour & op1)
{
	//if(!op1.weather || !op1.location) throw NODATA;
	out << "Weather: ";
	if(op1.weather) out << op1.weather;
	else out << "...";
	
	out << endl << "Location: ";
	if(op1.location) out << op1.location;
	else  out << "...";
	return out;
}


istream & operator >> (istream & in, Tour & op1)
{
	cout << "Weather: ";
	char weather_input[MAX];	
	if(op1.weather)delete [] op1.weather;
	in.get(weather_input, MAX, '\n');
	op1.weather = new char [strlen(weather_input) + 1];
	strcpy(op1.weather, weather_input);
	in.ignore(100, '\n');

	cout << "Location: ";
	char input_location[MAX];
	in.get(input_location, MAX, '\n');
	if(op1.location) delete [] op1.location;
	op1.location = new char [strlen(input_location) + 1];
	strcpy(op1.location, input_location);

	return in;
}


//Determines if the tour is the same as another tour location
bool Tour::operator == (const Tour & op1) const
{
	if(strcmp(location, op1.location))
		return false;

	return true;
}

bool Tour::operator == (const char * op1) const
{
	if(strcmp(location, op1))
		return false;

	return true;
}

bool Tour::operator != (const Tour & op1) const
{
	if(!strcmp(location, op1.location))
		return false;

	return true;
}

bool Tour::operator != (const char * op1) const
{
	if(!strcmp(location, op1))
		return false;

	return true;
}

//-----------------------------------------------------------------------------------------------//


//-------------------------------------------- Game ---------------------------------------------//

Game::Game(): Activity(), state(0), door(0)
{}


Game::Game(const Game & src): Activity(src), players(src.players), state(src.state)
{}


Game::Game(const char * new_weather, const array <string, 10> & new_players):
	Activity(new_weather), players(new_players), state(0), door(0)
{}


void Game::play()
{
	char o;
	int n {0};
	bool over = false;
	string stall;

	cout << border;
	cin >> stall;
	cin.ignore(100, '\n');
	system("clear");

	srand(time(NULL));
	if(state == 0)
	{
		door = 1 + (rand() % 5);
		for(int i = 3; i > 0; --i)
		{
			cout << "Starting in " << i << endl;
			sleep_for(seconds(1));
			system("clear");
		}

		++state;
	}


	if(state == 1)
	{	
		for(size_t i = 0; i < players.size() && !players[i].empty(); ++i)
		{
			cout << players[i] << "'s turn!\n";
			over = false;
			while(!over)
			{
				cout << state_1 << endl << "pick a door: ";
				cin >> o;
				o = tolower(o);
				n = o - 96;
				if(n < 1) n = 1;
				else if(n > 5) n = 5;

				system("clear");
				cout << state_2;
				sleep_for(seconds(4 + rand() % 4));
				system("clear");

				if(n == door)
				{
					cout << state_3;
					sleep_for(seconds(1));
					system("clear");
					sleep_for(seconds(4 + rand() % 4));
					cout << state_4;
					cout << '\a';
					cout << "GAME OVER!\n";
					cout << "type anything + Enter to continue\n";
					cin >> stall;
					cin.ignore(100, '\n');
					system("clear");

					if(rand() % 100 == 0)
					{
						cout << stay << endl;
						sleep_for(seconds(6));
						system("clear");
					}

					state = 0;
					over = true;
				}
			}
		}
	}
}


/*************
  input / output
 *************/

ostream & operator << (ostream & out, const array <string, 10> & op1)
{
	if(op1[0].empty())
		out << "...";

	else
	{
		out << "[";
		for(auto itr = op1.begin(); itr < op1.end(); ++itr)
		{
			if(!itr -> empty())
				out << *itr;

			if(itr + 1 < op1.end() && !((itr + 1) -> empty()))
				out << ", ";
		}
		out << "]";
	}
	return out;
}

ostream & operator << (ostream & out, const Game & op1)
{
	out << "Weather: ";
	if(op1.weather) out << op1.weather;
	else out << "...";

	out << endl << "Players: " << op1.players;

	return out;	
}


istream & operator >> (istream & in, Game & op1)
{
	cout << "Weather: ";
	char weather_input[MAX];
	if(op1.weather) delete [] op1.weather;
	in.get(weather_input, MAX, '\n');
	op1.weather = new char [strlen(weather_input) + 1];
	strcpy(op1.weather, weather_input);

	size_t size = op1.players.size();
	char agree {'y'};
	size_t count {0};
	cout << "WARNING: This will overwrite any previously entered players\n";
	while(agree == 'y' && count < size)
	{
		cin.ignore(MAX, '\n');
		cout << "Player" << (count + 1) << ": ";
		in >> op1.players[count];
		cin.ignore(MAX, '\n');
		++count;

		if(count < size)
		{
			cout << "\nAdd another player? y/n: ";
			cin >> agree;
			agree = tolower(agree);
		}

		else cout << "max number of players reached!\n\n";
	}

	return in;
}


/*********
  operator =
 *********/

Game & Game::operator = (const Game & src)
{
	if(this == &src)
		return * this;

	Activity::operator = (src);

	//difficulty = src.difficulty;

	for(size_t i = 0; i < src.players.size(); ++i)
		players[i] = src.players[i];

	return * this;
}

//The + Game::operator will allow you to add a player, or increase difficulty

Game operator + (const Game & op1, const string & op2)
{
	auto size = op1.players.size();
	if(!op1.players[size - 1].empty()) throw "max number of players reached!";
	array <string, 10> temp_players = op1.players;

	for(auto itr = temp_players.begin(); itr < temp_players.end(); ++itr)
	{
		if(itr -> empty())
		{
			*itr = op2;
			itr = temp_players.end();
		}
	}

	return Game(op1.weather, temp_players);
}


Game operator + (const string & op1, const Game & op2)
{
	auto size = op2.players.size();
	if(!op2.players[size - 1].empty()) throw "max number of players reached";
	array<string, 10> temp_players = op2.players;

	for(auto itr = temp_players.begin(); itr < temp_players.end(); ++itr)
	{
		if(itr -> empty())
		{
			*itr = op1;
			itr = temp_players.end();
		}
	}

	return Game(op2.weather, temp_players);
}


/*
Game operator + (const Game & op1, const int op2)
{
	if(op2 < 1) throw "expected a number over 0";
	int temp_difficulty  = op1.difficulty + op2;
	if(temp_difficulty > 20) temp_difficulty = 20;

	return Game(op1.weather, temp_difficulty, op1.players);
}


Game operator + (const int op1, const Game & op2)
{
	if(op1 < 1) throw "expected a number over 0";
	int temp_difficulty  = op2.difficulty + op1;
	if(temp_difficulty > 20) temp_difficulty = 20;

	return Game(op2.weather, temp_difficulty, op2.players);
}
*/

//The += Game::operator updates the current object
Game & Game::operator += (const string & op1)
{
	*this = *this + op1;

	return * this;
}

/*
Game & Game::operator += (const int op1)
{
	if(op1 < 1) throw "expected a number over 0";
	difficulty += op1;
	if(difficulty > 20) difficulty = 20;

	return * this;
}
*/

//operator - will allow you to remove a player, or decrease difficulty
Game operator - (const Game & op1, const string & op2)
{
	if(op1.players.empty()) throw "no players do remove at this time";

	int rm_flag {0};
	array <string, 10> temp_players = op1.players;
	for(auto it1 = temp_players.begin(); it1 < temp_players.end(); ++it1)
	{
		if(*it1 == op2)
		{
			++rm_flag;
			for(auto it2 = it1; it2 < temp_players.end(); ++it2)
			{
				if(it2 == temp_players.end() - 1) it2 -> clear();
				else *it2 = *(it2 + 1);
			}
		}
	}

	if(!rm_flag) throw "no player named ";
	return Game(op1.weather, temp_players);
}

/*
Game operator - (const Game & op1, const int op2)
{
	if(op2 < 1) throw "expected a number over 0";
	int temp_difficulty = op1.difficulty - op2;
	if(temp_difficulty < 1) temp_difficulty = 1;

	return Game(op1.weather, temp_difficulty, op1.players);
}


//The -= Game::operator updates the current object
Game & Game::operator -= (const Game & op1)
{
	difficulty -= op1.difficulty;
	if(difficulty < 1) difficulty = 1;

	return * this;
}


//Game & Game::operator -= (const string &){}


Game & Game::operator -= (const int op1)
{
	if(op1 < 1) throw "expeceted a number over 0";
	difficulty -= op1;
	if(difficulty < 1) difficulty = 1;

	return * this;
}
*/

//Determines if a player is or isnt in a game

bool Game::operator == (const string & op1) const
{
	for(auto itr = players.begin(); itr < players.end(); ++itr)
	{
		if(*itr == op1)
			return true;
	}

	return false;
}


bool Game::operator != (const string & op1) const
{
	for(auto itr = players.begin(); itr < players.end(); ++itr)
	{
		if(*itr != op1)
			return true;
	}

	return false;
}


//Determines the relation of number of players in a game
bool Game::operator == (const Game & op1) const
{
	if(players == op1.players)
		return true;

	return false;
}


bool Game::operator != (const Game & op1) const
{
	if(players != op1.players)
		return true;

	return false;
}


bool Game::operator < (const Game & op1) const
{
	for(size_t i = 0; i < players.size(); ++i)
	{
		if(players[i].empty() && !op1.players[i].empty())
			return true;

		else if(!players[i].empty() && op1.players[i].empty())
			return false;
	}

	return false;
}


bool Game::operator > (const Game & op1) const
{
	for(size_t i = 0; i < players.size(); ++i)
	{
		if(!players[i].empty() && op1.players[i].empty())
			return true;

		else if(players[i].empty() && !op1.players[i].empty())
			return false;
	}

	return false;
}


bool Game::operator <= (const Game & op1) const
{
	if(*this > op1)
		return false;

	return true;
}


bool Game::operator >= (const Game & op1) const
{
	if(*this < op1)
		return false;

	return true;
}

/*
//Determines the relation of the Game's difficulty
bool Game::operator == (const int op1) const
{
	if(difficulty == op1)
		return true;

	return false;
}


bool Game::operator != (const int op1) const
{
	if(difficulty != op1)
		return true;

	return false;
}


bool Game::operator < (const int op1) const
{
	if(difficulty < op1)
		return true;

	return false;
}


bool Game::operator > (const int op1) const
{
	if(difficulty > op1)
		return true;

	return false;
}


bool Game::operator <= (const int op1) const
{
	if(difficulty <= op1)
		return true;

	return false;
}


bool Game::operator >= (const int op1) const
{
	if(difficulty >= op1)
		return true;

	return false;
}


Game & Game::operator ++()
{
	if(difficulty < 20)
		++difficulty;

	return * this;
}	//Increases difficulty by one


Game & Game::operator --()
{
	if(difficulty > 1)
		--difficulty;

	return * this;
}	//Decreases difficulty by one


Game & Game::operator ++(int)
{
	if(difficulty < 20)
		++difficulty;

	return * this;
}	//Increases difficulty by one


Game & Game::operator --(int)
{
	if(difficulty > 1)
		--difficulty;

	return * this;
}	//Decreases difficulty by one
*/

//-----------------------------------------------------------------------------------------------//

//------------------------------------------- Party ---------------------------------------------//

Party::Party(): Activity()
{}


Party::Party(const char * new_weather, const string & new_event, list <string> & new_guests):
	Activity(new_weather), event(new_event), guests(new_guests)
{}


void Party::set_event(const string & key)
{
	event = key;
}


//I/O for the Party
ostream & operator << (ostream & out, const Party & op1)
{
	out << "Weather: ";
	if(op1.weather) out << op1.weather;
	else out << "...";

	out << endl << "Event: " << op1.event << endl << "Guests: ";
	if(op1.guests.empty()) out << "...";

	else
	{
		out << "[";
		for(auto itr = op1.guests.begin(); itr != op1.guests.end(); ++itr)
		{	
			out << *itr;
			if(++itr != op1.guests.end()) out << ", ";
			--itr;
		}
		out << "]";
	}
	return out;
}


istream & operator >> (istream & in, Party & op1)
{	
	cout << "Weather: ";
	char weather_input[MAX];
	if(op1.weather)	delete [] op1.weather;
	in.get(weather_input, MAX, '\n');
	op1.weather = new char [strlen(weather_input) + 1];
	strcpy(op1.weather, weather_input);
	in.ignore(100, '\n');

	cout << "Event or theme of this Party: ";
	in >> op1.event;

	op1.guests.clear();
	string guest;
	char agree {'y'};
	while(agree == 'y')
	{
		in.ignore(100, '\n');
		cout << "\nAdd a guest: ";
		in >> guest;
		op1.guests.push_back(guest);
		cout << "Enter another guest? y/n: ";
		cin >> agree;
	}

	return in;
}


//Adds guests 
Party & Party::operator = (const Party & src)
{
	if(this == &src)
		return * this;

	Activity::operator = (src);

	event = src.event;

	guests.clear();
	guests = src.guests;

	return * this;
}


Party operator + (const Party & op1, const Party & op2)
{
	list <string> temp_op1 = op1.guests;
	list <string> temp_op2 = op2.guests;
	temp_op1.merge(temp_op2);	

	return Party(op1.weather, op1.event, temp_op1);
}


Party operator + (const Party & op1, const string & op2)
{
	list <string> temp_op1 = op1.guests;	
	temp_op1.push_back(op2);

	return Party(op1.weather, op1.event, temp_op1);
}


Party operator + (const string & op1, const Party & op2)
{
	list <string> temp_op2 = op2.guests;
	temp_op2.push_back(op1);

	return Party(op2.weather, op2.event, temp_op2);
}


Party & Party::operator += (const Party & op1)
{
	list<string> temp = op1.guests;
	guests.merge(temp);

	return * this;
}


Party & Party::operator += (const string & op1)
{
	guests.push_back(op1);

	return * this;
}


//Removes guests
Party operator - (const Party & op1, const string & op2)
{
	list<string> temp_guests = op1.guests;
	temp_guests.remove(op2);

	return Party(op1.weather, op1.event, temp_guests);
}


Party & Party::operator -= (const string & op1)
{
	guests.remove(op1);

	return * this;
}


//Compares guest list sizes
bool Party::operator == (const Party & op1) const
{
	if(event == op1.event)
		return true;

	return false;
}


bool Party::operator != (const Party & op1) const
{
	if(event != op1.event)
		return true;

	return false;
}


//relational operators using string
bool Party::operator == (const string & op1) const
{
	if(event == op1)
		return true;

	return false;
}


bool Party::operator != (const string & op1) const
{
	if(event != op1)
		return true;

	return false;
}


//relational operators using size_t
bool Party::operator == (const size_t op1) const
{
	if(guests.size() == op1)
		return true;

	return false;
}


bool Party::operator != (const size_t op1) const
{
	if(guests.size() != op1)
		return true;

	return false;
}


bool Party::operator < (const size_t op1) const
{
	if(guests.size() < op1)
		return true;

	return false;
}


bool Party::operator > (const size_t op1) const
{
	if(guests.size() > op1)
		return true;

	return false;
}


bool Party::operator <= (const size_t op1) const
{
	if(guests.size() <= op1)
		return true;

	return false;
}


bool Party::operator >= (const size_t op1) const
{
	if(guests.size() >= op1)
		return true;

	return false;
}

//-----------------------------------------------------------------------------------------------//
