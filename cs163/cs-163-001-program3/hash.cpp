#include "program3.h"
using namespace std;


//Constructor
table::table(int size)
{
	hash = new node *[size];
	hash_size = size;

	for(int i = 0; i < size; ++i){hash[i] = nullptr;}
}

table::~table()
{
	for(int i = 0; i < hash_size; ++i)
	{
		node *current = hash[i];
		while(current)
		{	
			node *next = current -> next;	
			delete current;
			current = next;			
		}

		hash[i] = nullptr;
	}
	
	delete []hash;
}

//basic hash function
int table::hash_func(char *key)const
{	
	int length = strlen(key);
	int sum {0};

	for(int i = 0; i < length; ++i){sum += key[i];}
	return sum % hash_size;
}


//Insert function
int table::insert(char *key, trip &new_trip)
{
	if(!hash){return 0;}
	int i = hash_func(key);

	if(!hash[i])
	{
		hash[i] = new node;
		hash[i] -> info.copy_trip(new_trip);
		hash[i] -> next = nullptr;
	}

	else
	{
		node *temp = hash[i];
		hash[i] = new node;
		hash[i] -> next = temp;
		hash[i] -> info.copy_trip(new_trip);
	}

	return 1;
}


//Loads the trips from trips.txt line by line
int table::load_trips(trip &new_trip)
{
	ifstream file_in;

	file_in.open("trips.txt");

	if (!file_in)
		throw "file <trips.txt> is missing";

	char asub_loc[SIZE];
	char aloc[SIZE];
	char aact[SIZE];
	char atime[SIZE];
	char atravel_type[SIZE];
	char areqs[SIZE];
	//int i {1};

	if(!file_in.eof())
	{
		file_in.get(asub_loc, SIZE, dlm);
		file_in.ignore(100, dlm);	

		file_in.get(aloc, SIZE, dlm);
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

	if(strlen(asub_loc) && strlen(aloc) && strlen(aact) && strlen(atime) && strlen(atravel_type) && strlen(areqs))
	{
		new_trip.add_trip(asub_loc, aloc, aact, atime, atravel_type, areqs);
		insert(asub_loc, new_trip);
	}
	else throw "file <trips.txt> is empty";

	while(!file_in.eof())
	{
		file_in.get(asub_loc, SIZE, dlm);
		file_in.ignore(100, dlm);	

		file_in.get(aloc, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(aact, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atime, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(atravel_type, SIZE, dlm);
		file_in.ignore(100, dlm);

		file_in.get(areqs, SIZE, '\n');	
		file_in.ignore(100, '\n');	


		if(strlen(asub_loc) && strlen(aloc) && strlen(aact) && strlen(atime) && strlen(atravel_type) && strlen(areqs))
		{
			new_trip.add_trip(asub_loc, aloc, aact, atime, atravel_type, areqs);
			insert(asub_loc, new_trip);
		}
	}

	file_in.close();
	return 1;
}


//Displays all trips
int table::show_all()
{
	int o {1};
	
	//Checks if there are any trips to display
	bool is_empty = {true};
	

	//Traverses the table
	for(int i = 0; i < hash_size; ++i)
	{
		if(hash[i])
		{
			is_empty = false;
			node *current = hash[i];
			while(current)
			{
				cout << o++ << "  ";
				current -> info.show_trip();
				current = current -> next;
			}
		}
	}
	
	if(is_empty)
		throw "no trips to show";
	
	return 1;
}


//Displays the locations that match a user's input
int table::find_loc(char *key)
{
	int i = hash_func(key);
	if (!hash[i])
		throw "no location of this name found";
	node *current = hash[i];
	while(current)
	{	
		if(current -> info.sub_loc_cmp(key))
		{	
			if(i >= 0)
				cout << "\ntrips found:\n";
			current -> info.show_trip();
			i = -1; //record of there being a match
		}

		current = current -> next;
	}
	
	if(i >= 0)
		throw "no location of this name found";
	
	return 1;
}


//Retrieves a trip
int table::retrieve(char *key, trip &found)
{
	int i = hash_func(key);
	if(!hash[i])
		throw "no location of this name to retrieve";
	node *current = hash[i];
	while(current)
	{
		if(current -> info.sub_loc_cmp(key))
		{
			if(i == -1)
			{
				cout << "warning: multiple trips of this name were found\n"
					<< "retrieved first instance of this location...\n";
				return 1;
			}

			cout << "\nretrieved the following trip item:\n";
			current -> info.show_trip();
			found.copy_trip(current -> info);
			i = -1;
		}
		
		current = current -> next;
	}
	if(i == -1) return 1;

	throw "no location of this name to retrieve";
	//return 0;
}


//Removes a trip by location name (sub_loc)
int table::rm_trip(char *to_rm)
{
	int i = hash_func(to_rm);
	if(!hash[i])
		throw "no location of this name to delete";

	node *current = hash[i];
	node *hold = current;
	while(current)
	{
		if(current -> info.sub_loc_cmp(to_rm))
		{
			cout << "\nremoved the following trip item:\n";
			current -> info.show_trip();
			
			if(current == hash[i])
			{
				hash[i] = hash[i] -> next;
				//current -> info.remove();
			}
			
			else
			{	
				hold -> next = current -> next;
				//current -> info.remove();
			}
			
			delete current;
			return 1;	
		}
		
		hold = current;
		current = current -> next;
	}
	
	//delete hold;
	//delete current;
	throw "no location of this name to remove";
}


//Displays trips by act
int table::show_act(char *act_key)
{
	
	//Checks if there are any trips to display
	bool is_empty = {true};

	//Traverses the table
	for(int i = 0; i < hash_size; ++i)
	{
		if(hash[i])
		{
			node *current = hash[i];
			while(current)
			{	
				if(current -> info.act_cmp(act_key))
				{
					current -> info.show_trip();
					is_empty = false;
				}
				
				current = current -> next;
			}
		}
	}
	
	if(is_empty)
		throw "no trips of this name to show";
	
	return 1;
}



//Displays a visual for the chain lengths and various stats
int table::stats(int size)
{
	int sum {0};
	int avg {0};
	int count {0};
        int max {0};
	int min {0};
	
	//Checks if there are any trips to display
	bool is_empty = {true};
	
	for(int i = 0; i < hash_size; ++i)
	{
		if(hash[i])
		{
			is_empty = false;
			i = hash_size;
		}
	}
	
	if(is_empty)
		throw "no data to show in table object";
	
	//Traverses the table
	for(int i = 0; i < hash_size; ++i)
	{
		cout << i << "  ";
		if(hash[i])
		{
			++count;

			int chain_len {1};
			is_empty = false;
			node *current = hash[i];
			while(current)
			{
				cout << "I";
				++chain_len;
				current = current -> next;
			}
			cout << "         chain_len = " << chain_len;
			
			max = (max < chain_len)?chain_len:max;
			min = (min > chain_len)?chain_len:min;
			sum += chain_len;
		}
		
		cout << endl;
	}
	
	
	avg = sum / count;
	
	cout << "\n\nSTAT SUMMARY\n---------------------------\nmax chain_len: "
		<< max << "\nmin chain_len: " << min << "\ncount of chains: " << count
		<< "\nnumber unused indexes: " << (size - count) << "\naverage chain_len: " << avg
		<< "\n---------------------------\n";

	
	return 1;
}
