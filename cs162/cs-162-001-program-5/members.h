#include <iostream>
#include <cstring>
using namespace std;

const int NAME = 51;
const int FAV = 51;
const int DESC = 101;

struct food_cart
{
	char name[NAME];	//Name of cart
	char fav[FAV];		//Favorite food from that cart
	float cost;		//Cost of food
	char * desc;		//A description of the flavors and what the user likes about this food
	int spicy;		//How spicy the food is 0-10
};

struct node
{
	food_cart data;
	node * next;
};

class list
{
	public:
		list();

		void get_info(food_cart &);
		void add_info(food_cart &);
		void display();
		char get_menu();

		~list();
	private:
		node * head;
};
	
