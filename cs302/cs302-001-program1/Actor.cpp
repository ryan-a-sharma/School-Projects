//Actor.cpp
#include "Actor.h"
using namespace std;

/******************************************************************************
This file is for all things related to the actor class. The heirarchy works
like this: ActorArray HAS an array of Actors, Actor, HAS a MovieLLL, MovieLLL
HAS a head pointer to MovieNode. MovieNode IS a Movie, and has a next pointer.
This should create an array of actors, each with a LLL of movies they have.

Note: MovieLLL and Actor manage dynamic memory, and thus have a copy
constructor and assignment operator.
As of now, the array is implemented as a class, but it may be appropriate to
create a dynamic array of actors from main.
******************************************************************************/

//-----------------------------------------------------------------------------

Movie::Movie(): autograph(false)
{}


Movie::Movie(const string & mk_title, bool mk_autograph): title(mk_title), autograph(mk_autograph)
{}


void Movie::set_title(const string & mk_title)
{
	if(mk_title.empty()) throw "tried to create an empty title\n";
	
	title = mk_title;
}


void Movie::set_autograph(bool mk_autograph)
{
	autograph = mk_autograph;
}


void Movie::display() const
{
	if(title.empty()) throw "tried to display an empty title\n";
	cout << title << "\tyou ARE ";
	if(!autograph)
		cout << "NOT ";
	cout << "scheduled to get an autograph of this movie poster!\n";
}


bool Movie::is_title(const string & key) const
{
	if(title.empty()) throw "tried to compare an empty title\n";
	return key == title;
}


bool Movie::is_autograph() const
{
	return autograph;
}
//end Movie methods
//-------------------------------------------------------------------------------------------------

//--------------------------------MovieNode------------------------------------

MovieNode::MovieNode(): next(nullptr)
{}

MovieNode::MovieNode(const string & mk_title, bool mk_autograph): Movie(mk_title, mk_autograph), next(nullptr)
{}

MovieNode *& MovieNode::get_next()
{
	return next;
}


void MovieNode::set_next(MovieNode * mk_next)
{
	next = mk_next;
}


bool MovieNode::has_next() const
{
	return next;
}


void MovieNode::display() const
{
	Movie::display();
}	//review		


bool MovieNode::is_actor(const string & key) const
{
	return Movie::is_title(key);
}
//end MovieNode methods
//-----------------------------------------------------------------------------

//-----------------------------MovieLLL----------------------------------------

MovieLLL::MovieLLL(): head(nullptr)
{}


bool MovieLLL::is_empty() const
{
	if(head)
		return false;
	return true;
}

int MovieLLL::rm_movie(const string & key)
{
	if(key.empty())
		return 0;

	return rm_movie(head, key);
}

int MovieLLL::rm_movie(MovieNode *& head, const string & key)
{	
	if(!head)
		return 0;
	
	int count = 0;
	count = rm_movie(head -> get_next(), key);
	if(head -> is_title(key))
	{
		MovieNode * hold = head -> get_next();
		delete head;
		head = hold;
		++count;
	}	

	return count;
}


int MovieLLL::rm_all()
{
	return rm_all(head);
}

int MovieLLL::rm_all(MovieNode *& head)
{
	if(!head)
		return 0;

	int count = 0;
	count = 1 + rm_all(head -> get_next());
	delete head;
	head = nullptr;
	return count;
}


void MovieLLL::mk_movie(const string & title, bool autograph)
{
	MovieNode * mk_node = new MovieNode(title, autograph);
	mk_node -> set_next(head);
	head = mk_node;
}


int MovieLLL::display_movie(const string & key) const
{
	return display_movie(head, key);
}

int MovieLLL::display_movie(MovieNode * head, const string & key) const
{
	if(!head)
		return 0;

	if(head -> is_title(key))
	{
		head -> display();
		return 1 + display_movie(head -> get_next(), key);
	}
	
	return display_movie(head -> get_next(), key);
}

	
int MovieLLL::display_all() const
{
	int count = display_all(head);
	
	if(!count)
	{
		cout << "none\n";
	}
	
	cout << endl;
	return count;
}

int MovieLLL::display_all(MovieNode * head) const
{
	if(!head)
		return 0;
	head -> display();

	return 1 + display_all(head -> get_next());
}


bool MovieLLL::find_movie(const string & key) const
{
	return find_movie(head, key);
}

bool MovieLLL::find_movie(MovieNode * head, const string & key) const
{
	if(!head)
		return false;

	if(!head -> is_title(key))
		return find_movie(head -> get_next(), key);

	else
		return true;
}


int MovieLLL::deep_copy(const MovieLLL & src)
{
	if(!src.head)
		return 0;

	return deep_copy(head, src.head);
}

int MovieLLL::deep_copy(MovieNode *& dest, MovieNode * src)
{
	if(!src)
	{
		dest = nullptr;
		return 0;
	}

	dest = new MovieNode(*src);

	return 1 + deep_copy(dest -> get_next(), src -> get_next());
} 


MovieLLL::MovieLLL(const MovieLLL & src): head(nullptr)
{
	deep_copy(head, src.head);
}


MovieLLL & MovieLLL::operator=(const MovieLLL & src)
{
	if(this != &src)
	{	
		if(head)
			rm_all();

		deep_copy(src);
	}

	return * this;
}


MovieLLL::~MovieLLL()
{
	rm_all();
}

//end MovieLLL methods
//-----------------------------------------------------------------------------

//----------------------------Actor--------------------------------------------

Actor::Actor(): Celebrity(""), time(nullptr)
{}


Actor::Actor(const string & mk_name, const string & mk_time): Celebrity(mk_name)
{
	time = new char[mk_time.size() + 1];
	strcpy(time, mk_time.c_str());
}

/*
void Actor::set_time(const string & mk_time)
{
	if(time)
		delete [] time;

	time = new char[mk_time.size() + 1];
	strcpy(time, mk_time.c_str());
}
*/

void Actor::mk_movie(const string & mk_title, bool mk_autograph)
{
	movie_list.mk_movie(mk_title, mk_autograph);
}


int Actor::display_movie(const string & key) const
{
	return movie_list.display_movie(key);
}


int Actor::display_all() const
{
	if(!Celebrity::display())
		return 0;

	if(!time)
		cout << "no scheduled time with this actor yet\n";
	else
		cout << "autograph signing at " << time << endl;
	
	cout << "This actor is signing posters for these movies:\n\n";
	
	if(movie_list.is_empty())
		cout << "none\n\n\n";

	else
		movie_list.display_all();
	
	return 1;
}


int Actor::rm_movie(const string & key)
{
	return movie_list.rm_movie(key);
}


int Actor::rm_all()
{
	return movie_list.rm_all();
}


Actor::Actor(const Actor & src): Celebrity(src), time(nullptr), movie_list(src.movie_list)
{	
	if(time)
		delete [] time;

	time = new char[strlen(src.time) + 1];
	strcpy(time, src.time);
}


Actor & Actor::operator=(const Actor & src)
{
	if(this == &src)
		return * this;
	
	Celebrity::operator=(src);

	if(time)
		delete [] time;

	
	movie_list.rm_all();
	
	time = new char[strlen(src.time) + 1];
	strcpy(time, src.time);

	movie_list.deep_copy(src.movie_list);

	return * this;
}


Actor::~Actor()
{
	if(time)
	{
		delete [] time;
		time = nullptr;
	}
	
	movie_list.rm_all();	
}
//end Actor class
//-----------------------------------------------------------------------------

//----------------------------ActorArray---------------------------------------

//____________________________Primary Actor Methods____________________________

ActorArray::ActorArray()
{}


int ActorArray::display_all() const
{
	if(actor_array.empty())
		return 0;	

	return display_all(0);
}

int ActorArray::display_all(unsigned int index) const
{
	if(index == actor_array.size())
		return 0;

	actor_array[index].display_all();
	++index;

	return 1 + display_all(index);
}


int ActorArray::rm_all()
{
	if(actor_array.empty())
		return 0;
	
	int size = 0;
	size = actor_array.size();
	actor_array.clear();
	return size;
}



int ActorArray::find_actor(const string & key) const
{
	if(actor_array.empty())
		return 0;

	return find_actor(key, 0);
}

int ActorArray::find_actor(const string & key, unsigned int index) const
{
	if(index == actor_array.size())
		return 0;

	if(actor_array[index].is_name(key))
		return 1 + index;
	
	++index;
	return find_actor(key, index);
}


int ActorArray::display_actor(const string & key) const
{
	if(!find_actor(key))
		return 0;

	return display_actor(key, 0);
}

int ActorArray::display_actor(const string & key, unsigned int index) const
{
	if(index == actor_array.size())
		return 0;

	if(actor_array[index].is_name(key))
	{
		actor_array[index].display();
		++index;
		return 1 + display_actor(key, index);
	}
	
	++index;
	return display_actor(key, index);
}
	
void ActorArray::mk_actor(const string & mk_name, const string & mk_time)
{
	Actor mk_actor = Actor(mk_name, mk_time);
	actor_array.push_back(mk_actor);
}	


int ActorArray::rm_actor(const string & key)
{
	if(actor_array.empty())
		return 0;

	return rm_actor(key, 0);	
}

int ActorArray::rm_actor(const string & key, unsigned int index)
{
	if(index == actor_array.size())
		return 0;

	if(actor_array[index].is_name(key))
	{
		actor_array.erase(actor_array.begin() + index);
		return 1;
	}	
	
	++index;
	return rm_actor(key, index);
}
//_____________________________________________________________________________

//____________________________Actor Movie List Methods_________________________

void ActorArray::actor_mk_movie(int index, const string & mk_title, bool mk_autograph)
{
	actor_array[index].mk_movie(mk_title, mk_autograph);	
}


int ActorArray::actor_display_movie(int index, const string & key) const
{
	return actor_array[index].display_movie(key);
}


int ActorArray::actor_display_all(int index) const
{
	return actor_array[index].display_all();
}


int ActorArray::actor_rm_movie(int index, const string & key)
{
	return actor_array[index].rm_movie(key);
}


int ActorArray::actor_rm_all(int index)
{
	return actor_array[index].rm_all();
}

//_____________________________________________________________________________

//end ActorArray methods
//-----------------------------------------------------------------------------

//=========================== End Actor.cpp ===================================
