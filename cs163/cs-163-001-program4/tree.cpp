#include "tree.h"
using namespace std;

tree::tree() {root = nullptr;}

//remove all of the tree
int tree::rm(node *&root)
{
	if(root)
	{
		rm(root -> left);
		rm(root -> right);
		delete root;
		//root = nullptr;	
	}

	return 0;
}

tree::~tree() {rm(root);}


//add a location to the tree
int tree::add_loc(char *loc, trip &new_trip)
{

	if(!root)
	{
		root = new node;
		root -> info.copy_trip(new_trip);
		root -> left = nullptr;
		root -> right = nullptr;
		return 1;
	}

	int exit_status = add_loc(loc, root, new_trip);
	if(!exit_status) throw "this location already exists";
	
	return exit_status;
}


int tree::add_loc(char *loc, node *&root, trip &new_trip)
{
	//always we add at a leaf
	if(!root)
	{
		root = new node;
		root -> info.copy_trip(new_trip);
		root -> left = nullptr;
		root -> right = nullptr;
		return 1;
	}
	
	//to find is less than root
	if(root -> info.loc_cmp(loc) > 0)
		return add_loc(loc, root -> left, new_trip);

	//we go right
	else if(root -> info.loc_cmp(loc) < 0)
		return add_loc(loc, root -> right, new_trip);

	//this location is a match and exists...
	else return 0;
}

int tree::display_all()
{
	if(!root)
	{
		throw "no trips to display";
	}

	display_all(root);

	return 1;
}

int tree::display_all(node *&root)
{
	if(root)
	{
		display_all(root -> right);
		root -> info.show_trip();
		display_all(root -> left);
	}

	return 0;
}


//remove a location by name
int tree::rm_loc(char *to_find)
{
	if(!root) throw "no trips to remove";

	if(!root -> left && !root -> right && root -> info.loc_cmp(to_find) == 0)
	{	delete root;
		root = nullptr;
		return 1;
	}

	else
		if(!rm_loc(root, to_find)) throw "no matching location";

	return 1;
}


//recursive function
int tree::rm_loc(node *&root, char *key)
{
	if(!root) return 0;

	if(root -> info.loc_cmp(key) > 0)
	{
		return rm_loc(root -> left, key);
	}

	else if(root -> info.loc_cmp(key) < 0)
		return rm_loc(root -> right, key);

	else
	{
		//     \0 <<-- node -->> ? 
		if(!root -> left)
		{
			node *temp = root -> right;
			delete root;
			root = temp;
		}

		//     info <<-- node -->> \0 
		else if(!root -> right) 
		{
			node *temp = root -> left;
			delete root;
			root = temp;
		}

		//     info <<-- node -->> info 
		else
		{
			node *rmin = root -> right;
			node *rmin_root = root;
			if(!rmin -> left)
			{
				root -> info.copy_trip(rmin -> info);	
				node *temp = rmin -> right;
				delete rmin;
				rmin_root -> right = temp;			
			}

			else
			{
				while (rmin -> left)
				{
					rmin_root = rmin;
					rmin = rmin -> left;
				}

				root -> info.copy_trip(rmin -> info);	
				node *temp = rmin -> right;
				delete rmin;
				rmin_root -> left = temp;
			}
		}	
	}

	return 1;
}


int tree::retrieve_loc(char *to_find, trip &a_trip)
{
	if(!root) throw "no trips to retrieve";

	else if (root -> info.loc_cmp(to_find) == 0)	
	{
		a_trip.copy_trip(root -> info);
		return 1;
	}

	if(!retrieve_loc(to_find, a_trip, root)) throw "no matching location";

	return 0;
}


//retrieves a trip
int tree::retrieve_loc(char *to_find, trip &a_trip, node *&root)
{
	if(!root) return 0;

	if(root -> info.loc_cmp(to_find) > 0)
		return retrieve_loc(to_find, a_trip, root -> left);

	else if(root -> info.loc_cmp(to_find) < 0)
		return retrieve_loc(to_find, a_trip, root -> right);

	else
	{
		a_trip.copy_trip(root -> info);
		a_trip.show_trip();
		return 1;	
	}

}


//displays the matches for an activity
int tree::display_act(char *act_key)
{
	if(!root) throw "no trips have been added";
	
	bool exists = false;	
	display_act(act_key, root, exists);
	
	if(!exists) throw "attraction not found";
	return 1;	
}


//recursive call
int tree::display_act(char* act_key, node *&root, bool &exists)
{
	if(root)
	{
		display_act(act_key, root -> left, exists);
		if(root -> info.act_cmp(act_key) == 0)	
		{
			root -> info.show_trip();
			exists = true;
		}
		display_act(act_key, root -> right, exists);
	}

	return 1;
}


//determines height of the tree
int tree::height()
{
	if(!root) throw "no root in height()";
	
	if(!root -> left && !root -> right)
		return 0;
	
	return height(root);
}


//recursive call
int tree::height(node *&root)
{
	if(!root) return -1;
	int lval = 1 + height(root -> left);	
	int rval = 1 + height(root -> right);	
	return max(lval, rval);
}


//loads the trips from trips.txt line by line
int tree::load(trip &new_trip)
{
	ifstream file_in;

	file_in.open("trips.txt");

	if (!file_in)
		throw "file <trips.txt> is missing";

	char aloc[SIZE];
	char aarea[SIZE];
	char aact[SIZE];
	char atime[SIZE];
	char atravel_type[SIZE];
	char areqs[SIZE];
	int i {0};

	if(!file_in.eof())
	{
		file_in.get(aloc, SIZE, dlm);
		file_in.ignore(100, dlm);	

		file_in.get(aarea, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(aact, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atime, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atravel_type, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(areqs, SIZE, '\n');
		file_in.ignore(100, '\n');	

	}

	if(strlen(aloc) && strlen(aarea) && strlen(aact) && strlen(atime) && strlen(atravel_type) && strlen(areqs))
	{
		new_trip.add_trip(aloc, aarea, aact, atime, atravel_type, areqs);
		add_loc(aloc, new_trip);
		++i;
	}
	else throw "file <trips.txt> is empty";

	while(!file_in.eof())
	{
		file_in.get(aloc, SIZE, dlm);
		file_in.ignore(100, dlm);	

		file_in.get(aarea, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(aact, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atime, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atravel_type, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(areqs, SIZE, '\n');	
		file_in.ignore(100, '\n');	


		if(strlen(aloc) && strlen(aarea) && strlen(aact) && strlen(atime) && strlen(atravel_type) && strlen(areqs))
		{
			new_trip.add_trip(aloc, aarea, aact, atime, atravel_type, areqs);
			add_loc(aloc, new_trip);
			++i;
		}
	}

	file_in.close();
	return i;
}
