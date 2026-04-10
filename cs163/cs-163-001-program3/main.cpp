#include "program3.h"
#include "menu.h"
using namespace std;

//Ryan Sharma - Program 3
//Main program for this assignment
//
//
//
//



int main()
{
	int size {500};
	int prime_size {1021}; //1021 is a prime number
	
	int result {0};
	char opt {'\0'};		
	char sub_loc[SIZE];
	char loc[SIZE];
	char act[SIZE];
	char time[SIZE];
	char travel_type[SIZE];
	char reqs[SIZE];

	char to_find[SIZE];

	trip new_trip, atrip;
	table my_trips(size), prime(prime_size);

	do
	{
		get_menu(opt);

		switch(opt)
		{
			case 'a':
				get_trip(sub_loc, loc, act, time, travel_type, reqs);
				new_trip.add_trip(sub_loc, loc, act, time, travel_type, reqs);
				result = my_trips.insert(sub_loc, new_trip);
				prime.insert(sub_loc, new_trip);
				break;	

			case 'b':	
				try{result = my_trips.load_trips(atrip);}
				catch(const char *err){cerr << "Oops... " << err << endl;}
				
				try{prime.load_trips(atrip);}
				catch(const char *err){cerr << "N/A\n";}
				break;

			case 'c':
				try{my_trips.show_all();}		
				catch(const char *err){cerr << "Oops... " << err << endl;}
				break;	

			case 'd':
				get_input(to_find, 0);
				try{result = my_trips.find_loc(to_find);}
				catch(const char *err){cerr << "Oops... " << err << endl;}
				break;

			case 'e':
				get_input(to_find, 0);	
				try{result = my_trips.retrieve(to_find, atrip);}
				catch(const char *err){cerr << "Oops... " << err << endl;}
				break;
			
			case 'f':
				get_input(to_find, 0);
				try{result = my_trips.rm_trip(to_find);}	
				catch(const char *err){cerr << "Oops... " << err << endl;}
				break;
	
			case 'g':
				get_input(to_find, 1);	
				try{result = my_trips.show_act(to_find);}	
				catch(const char *err){cerr << "Oops... " << err << endl;}
				break;
					
			case 'h':
				cout << "\n\nnormal table size:\n";
				try{result = my_trips.stats(size);}
				catch(const char *err){cerr << "Oops... " << err << endl;}
				
				cout << "**************************************************************************************"
					<<"\n\nprime table size:\n";
				try{prime.stats(prime_size);}
				catch(const char *err){cerr << "N/A\n";}
				break;
	
			case 'i': 
				client_about();
				break;
			
			cout << endl << result; 
			if(!result && opt != 'g')
				cout << "  (function failure)" << endl;
		}
	
	} while(opt != '!');


	return 0;
}
