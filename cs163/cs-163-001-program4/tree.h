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
const int LOC = 0;
const int ACT = 1;
const char dlm = '|';
class trip
{
	public:
		trip();
		int remove();
		int add_trip(char *, char *, char *, char *, char *, char *);
		int copy_trip(trip &);
		int show_trip();
		int loc_cmp(char *);
		int act_cmp(char *);
		~trip();
	private:
		char *loc;
		char *area;
		char *act;
		char *time;
		char *travel_type;
		char *reqs;		//Additional requirements of the activities ie. sunglasses for a beach trip
};


//bst
//*************************************************************************************************************
struct node
{
	trip info;
	node *left;
	node *right;
};


class tree
{
	public:
		tree();
	       ~tree();
		int add_loc(char *, trip &);	
		int display_all();
		int retrieve_loc(char *, trip &);
		int rm_loc(char *);
		int display_act(char *);
		int height();
				
		int load(trip &);	
		
	private:
		node *root;
		int add_loc(char *, node *&, trip &);
		int display_all(node *&);
		int rm_loc(node *&, char *);
		int retrieve_loc(char *, trip &, node *&);
		int rm(node *&);
		int display_act(char *, node *&, bool &);
		int height(node *&);
};
