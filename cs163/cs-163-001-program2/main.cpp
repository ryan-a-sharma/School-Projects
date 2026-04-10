#include "binder.h"
using namespace std;

//Main function that will run client test program
//Will create a stack of binders, and a queue list of 
//todo items. 
//
//
void print_menu(char &);


int main()
{
	stack my_binders;
	binder to_push[100];
	todo to_queue[100];
	queue object[100];

	char subject[100];
	char name[100];
	char desc[300];
	char link[100];
	char due_date[100];
	char status;
	char eta [100];
	
	int i = 0;
	int j = 0;
	char opt = '\0'; //short for option
	
	cout << "-CS163 Program #2: binder and todo manager client test program\n"
		<< "note, that once you push a stack, the queued items for that\nstack will no longer be editable\n\n\n";
	
	while(opt != '0')
	{
		print_menu(opt);	
		switch(opt)
		{	
			case '1':
				cout << "pushing to stack...\n\nsubject: ";
				cin.get(subject, 100, '\n');
				cin.ignore(100, '\n');
				
				cout << "description: ";
				cin.get(desc, 300, '\n');
				cin.ignore(100, '\n');	
				
				cout << "due date: ";
				cin.get(due_date, 100, '\n');
				cin.ignore(100, '\n');	

				cout << "completion status (y/n): ";
				cin >> status;
				cin.ignore(100, '\n');
				
				if(tolower(status) == 'n')
					to_push[i].create(subject, desc, due_date, false, object[i]);
				else	
					to_push[i].create(subject, desc, due_date, true, object[i]);
				

				my_binders.push(to_push[i]);
				++i;
				break;
			
			case '2':
				my_binders.display();	
				break;	
			
			case '3':
				cout << "popping stack...";
				my_binders.pop();	
				break;
			
			case '4':
				cout << "peeking stack...\n\n";
				my_binders.peek();
				break;	

			case '5':
				cout << "enqueueing...\n\nname: ";
				cin.get(name , 100, '\n');
				cin.ignore(100, '\n');

				cout << "description: ";
				cin.get(desc, 100, '\n');
				cin.ignore(100, '\n');

				cout << "link: ";
				cin.get(link , 100, '\n');
				cin.ignore(100, '\n');

				cout << "estimated time of completion: ";
				cin >> eta;
				cin.ignore(100, '\n');
				
				to_queue[j].create(name, desc, link, eta);
				object[i].enqueue(to_queue[j]);
				++j;
				break;

			case '6':
				object[i].display();	
				break;	

			case '7':
				object[i].dequeue();
				break;

			case '8':
				object[i].peek();
				break;	

		}

		cout << "\n\n\n";
	}	

	return 0;
}


void print_menu(char & opt)
{
	cout << "[1] push stack (binder and queue list)\n[2] display stack\n[3] pop stack (binder)\n[4] peek stack(binder)\n"
		<< "[5] enqueue todo items\n[6] display queue\n[7] dequeue (todo)\n[8] peek queue (todo)\n" 
		<< "[0] exit" << endl;

	cout << "\n\nEnter opt (0-8): ";
	cin >> opt;
	cin.ignore(100, '\n');	
}	
