//Actor.h
#pragma once
#include "Celebrity.h"
#include <vector>

using std::vector;

/**************************************************************************************************
The Actor class is derived from the celebrity class, and has a MovieLLL (a list of MovieNodes,
where each node is a Movie). Movie has a title and a bool to determine if the user wants to get an
autograph for that movie. ActorArray has an array of actors
**************************************************************************************************/

class Movie
{
	public:
		Movie();
		Movie(const string & mk_title, bool mk_autograph);
		void set_title(const string & setup_title);
		void set_autograph(bool mk_autograph);
		void display() const;
		bool is_title(const string & key) const;
		bool is_autograph() const;

	private:
		string title;
		bool autograph;
};


class MovieNode: public Movie
{
	public:
		MovieNode();
		MovieNode(const string & mk_title, bool mk_autograph);
		MovieNode *& get_next();
		void set_next(MovieNode * mk_next);
		bool has_next() const;
		void display() const;				//review
		bool is_actor(const string & key) const;

	private:
		MovieNode * next;
};


class MovieLLL	//dynamic
{
	public:
		MovieLLL();
		bool is_empty() const;
		int rm_movie(const string & key);
		int rm_all();
		void mk_movie(const string & mk_title, bool mk_autograph);
		int display_movie(const string & key) const;
		int display_all() const;
		bool find_movie(const string & key) const;
		int deep_copy(const MovieLLL & src);
		MovieLLL(const MovieLLL & src);
		MovieLLL & operator=(const MovieLLL & src);
		~MovieLLL();
	
	private:
		MovieNode * head;
		
		int rm_movie(MovieNode *& head, const string & key);
		int rm_all(MovieNode *& head);
		int display_all(MovieNode * head) const;
		bool find_movie(MovieNode * head, const string & key) const;
		int display_movie(MovieNode * head, const string & key) const;
		int deep_copy(MovieNode *& dest, MovieNode * src);
};


class Actor: public Celebrity	//dynamic
{
	public:
		Actor();
		Actor(const string & mk_name, const string & mk_time);
		//void set_time(const string & setup_time);
		void mk_movie(const string & mk_title, bool mk_autograph);
		int display_movie(const string & key) const;
		int display_all() const;
		int rm_movie(const string & key);
		int rm_all();
		Actor(const Actor & src);			//review
		Actor & operator=(const Actor & src);	 	//review
		~Actor();	

	private:
		char *time;
		MovieLLL movie_list;
};


class ActorArray
{
	public:
		ActorArray();
		int display_all() const;
		int rm_all();
		void mk_actor(const string & mk_name, const string & mk_time);
		int find_actor(const string & key) const;
		int display_actor(const string & key) const;
		void replace_actor(const string & mk_name, const string & mk_time, unsigned int index); 
		int mk_actor_movie(const string & title, bool autograph);
		int rm_actor(const string & key);
		void actor_mk_movie(int index, const string & mk_title, bool mk_autograph);
		int actor_display_movie(int index, const string & key) const;
		int actor_display_all(int index) const;
		int actor_rm_movie(int index, const string & key);
		int actor_rm_all(int index);
		//int count_actors() const;
		
	private:
		vector<Actor> actor_array;
		
		int display_all(unsigned int index) const;
		int find_actor(const string & key, unsigned int index) const;
		int display_actor(const string & key, unsigned int index) const;
		int rm_actor(const string & key, unsigned int index);
};
