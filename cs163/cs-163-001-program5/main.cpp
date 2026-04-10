#include "graph.h"
#include "menu.h"
using namespace std;



int main()
{
	char opt {'\0'};
	//int ret_val = 0;
	int source_index;
	int dest_index;
	char task [SIZE] {'\0'};

	graph plan;

	do
	{
		get_menu(opt);
		switch(opt)
		{
			case 'a':
				get_input(task);
				plan.insert_vertex(task);
				break;
			
			case 'b':
				cout << "Enter the index of an item that you have to do, and the index of an item that "
				<< "you must complete before...\n";
				
				plan.display_index();

				cout << "index of dependent item: ";
				cin >> dest_index;
				cin.ignore(100, '\n');

				cout << "index of prerequisite: ";
				cin >> source_index;
				cin.ignore(100, '\n');
					
				if(!plan.insert_edge(source_index, dest_index)) cerr << "somthing went wrong.\n" 
				<< "make sure that:\n\tthis connection does not already exist\n\tindex is valid\n\tindices don't match\n";
				break;

			case 'c':
				cout << "-> shows tasks that may be completed after the task in [] is completed.\n";
				plan.display_all();
				break;
			
			case 'i':
				client_about();		
				break;

			case'!': break;

			default:
				cerr << "Unrecognized option. Try agian.\n";
				break;
		}

	} while(opt != '!');


	return 0;
}
