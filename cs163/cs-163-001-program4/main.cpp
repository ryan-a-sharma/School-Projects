#include "tree.h"
#include "menu.h"
using namespace std;




int main()
{
	trip new_trip, a_trip;
	tree my_trips;
	
	int result {0};
	char opt {'\0'};		

	char loc[SIZE];
	char area[SIZE];
	char act[SIZE];
	char time[SIZE];
	char travel_type[SIZE];
	char reqs[SIZE];
	
	char to_find[SIZE];
	do
	{
		get_menu(opt);
		switch(opt)
		{	
			case 'a':
				get_trip(loc, area, act, time, travel_type, reqs);
				new_trip.add_trip(loc, area, act, time, travel_type, reqs);
				try{result = my_trips.add_loc(loc, new_trip);}
				catch(const char *err)
				{	
					result = 0;
					cerr << "Oops... " << err << endl;
				}
				break;

			case 'b':
				try{result = my_trips.load(new_trip);}
				catch(const char *err)
				{	
					result = 0;
					cerr << "Oops... " << err << endl;
				}
				if(result) cout << result << " trips loaded" << endl;
				break;

			case 'c':
				try{result = my_trips.display_all();}
				catch(const char *err)
				{
					result = 0;
					cerr << "Oops... " << err << endl;
				}
				break;

			case 'd':
				get_input(to_find, LOC);	
				try{result = my_trips.rm_loc(to_find);}
				catch(const char *err)
				{
					result = 0;
					cerr << "Oops... " << err << endl;
				}
				break;	
			
			case 'e':
				get_input(to_find, LOC);
				cout << "\nretrieved this trip...\n";
				try{result = my_trips.retrieve_loc(to_find, a_trip);}
				catch(const char *err)
				{
					result = 0;
					cerr << "Oops... " << err << endl;
				}
				break;
			
			case 'f':
				get_input(to_find, ACT);
				try{result = my_trips.display_act(to_find);}	
				catch(const char *err)
				{	
					result = 0;	
					cerr << "Oops... " << err << endl;
				}
				break;

			case 'g':
				try{result = my_trips.height();}
				catch(const char *err)
				{
					result = -1;
					cerr << "Oops... " << err << endl;
				}

				if(result >= 0) cout << "tree height: " << result << endl;

				++result;
				break;

			case 'i':
				client_about();	
				break;
		}

		if(!result && opt != '!') cout << "\nfunction fail.\n";
		else cout << "success.\n";

	} while (opt != '!');




	return 0;
}
