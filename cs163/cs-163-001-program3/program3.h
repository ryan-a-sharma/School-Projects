#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>

//Ryan Sharma - Program 3
//Header file fo program
//
//
//
//

const int SIZE = 101;
const char dlm = '|';
class trip
{
	public:
		trip();
		int remove();
		int add_trip(char *, char *, char *, char *, char *, char *);
		int copy_trip(trip &);
		int show_trip();
		int sub_loc_cmp(char *);
		int act_cmp(char *);
		~trip();
	private:
		char *sub_loc;
		char *loc;
		char *act;
		char *time;
		char *travel_type;
		char *reqs;		//Additional requirements of the activities ie. sunglasses for a beach trip
};






//Hash table
//*************************************************************************************************************
struct node
{
	trip info;
	node *next;
};


class table
{
	public:
		table(int size = 100); //constructor, which needs the size to create the array
		int insert(char *, trip &);
		int load_trips(trip &);
		int show_all();
		int find_loc(char *);
		int retrieve(char *, trip &);
		int rm_trip(char *); //rm for remove
		int show_act(char *);
		int stats(int);
		~table();

	private:
		int hash_func(char *) const;
		node **hash;
		int hash_size;
		int prime_hash(char *) const;
};
