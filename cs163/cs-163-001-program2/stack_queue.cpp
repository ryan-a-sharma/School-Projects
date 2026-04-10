#include "binder.h"
using namespace std;

//Memeber body functions
//
//
//


stack::stack()
{
	head = nullptr;
	index = 0;
};


stack::~stack()
{
	node *temp = head;
	while(temp)
	{
		head = head -> next;
		delete []temp -> data;
		delete temp;
		temp = head;
	}

	head = nullptr;
}


//Pushes a new binder on top of the stack
int stack::push(binder & to_push)
{ 
	if(!head)
	{
		head = new node;
		head -> data = new binder[MAX];
		head -> data[index].copy(to_push);
		head -> next = nullptr;
	}

	else if(index == MAX)
	{
		node * temp = head;
		index = 0;

		head = new node;
		head -> data = new binder[MAX];
		head -> data[index].copy(to_push);
		head -> next = temp;
	}
	else
	{
		head -> data[index].copy(to_push);
	}
	
	++index;
	return 1;
}


//displays all of the entries
int stack::display()
{
	//Empty list case
	if(!head){return 0;}
	
	node *temp = head;
	
	for (int i = 0; i < index; ++i){temp -> data[i].display();}
	
	if(!temp -> next)
		return 1;
	temp = temp -> next;
	//traversal
	while(temp)
	{
		//Assumes that other nodes have their stacks full
		for (int i = 0; i < MAX; ++i){temp -> data[i].display();}
		cout << "*End of stack\n";
		temp = temp -> next;
	}

	return 1;
}


//Removes the most recently added binder
int stack::pop()
{
	//Case of empty list
	if(!head)
		return 0;

	--index;
	return 1;
}

int stack::peek()
{
	if(!head)
		return 0;

	node *temp = head;
	if(index == 0 && temp -> next)
	{
		temp -> next -> data[MAX - 1].display();
		return 1;
	}
	if(index == 0 && !temp -> next){return 0;}
	
	temp -> data[index -1].display();
	return 1;
}
//---------------------------------------------------------------------------------------------------------------
//Queue member functions
//

queue::queue()
{
	rear = nullptr;
}

//Destructor
queue::~queue()
{
	if(rear)
	{
		qnode *temp = rear -> next;
		qnode *hold = rear;
		rear = rear -> next;
		hold -> next = nullptr;
		
		while(temp)
		{
			rear = rear -> next;
			delete temp;
			temp = rear;
		}	
	}
}

int queue::display()
{
	if(!rear)
		return 0;

	qnode *show = rear -> next;
	
	while(show != rear)
	{
		show -> task.display();
		show = show -> next;
	}
	if(show == rear){show -> task.display();}
	return 1;
}


int queue::enqueue(const todo & new_todo)
{
	if(!rear)
	{
		rear = new qnode;

		//Copy data
		rear -> task.copy(new_todo);
		rear -> next = rear;

		return 1;
	}

	qnode *temp = rear -> next;
	qnode *enq = new qnode;
	rear -> next = enq;
	rear = enq;
	enq -> next = temp;

	//Copy the data...
	enq -> task.copy(new_todo);

	return 1;
}

int queue::dequeue()
{
	if(!rear)
		return 0;

	else if(rear -> next == rear)
	{
		delete rear;
		rear = nullptr;

		return 1;
	}

	qnode *hold = rear -> next;
	rear -> next = hold -> next;
	delete hold;
	hold = nullptr;
	return 1;
}


int queue::peek()
{
	if(!rear)
		return 0;

	qnode *show = rear -> next;
	show -> task.display(); 

	return 1;
}
