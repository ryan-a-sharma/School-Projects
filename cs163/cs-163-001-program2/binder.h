#include <iostream>
#include <cstring>
#include <cctype>


//This header file specifies 3 struct classes, (two of which .
//are nodes, and an additional struct for the todo item), and three
//classes that manage a binder, stack, and queue distinctly 
//

const int MAX = 3;

class todo	//about the to do item
{
	public: 
		todo();
		~todo();
		int create(char *name, char *desc, char *link, char *eta);
		int copy(const todo & new_todo);
		int display();
	private:	
		char *name;
		char *desc;
		char *link;
		char *eta;	//estimated time to do this
};

	
struct qnode		//q short for queue
{
        todo task;
        qnode *next;
};

class queue
{
	public:
		queue();
		~queue();
		int display();
		int enqueue(const todo &);
		int dequeue();
		int peek();

	private:	
		qnode *rear;
};


class binder
{
	public:
	       	binder();
		~binder();	
		int create(char *new_subject, char *new_desc, char *new_date, bool new_status, queue &new_bind_todo);
		int copy(binder & new_binder);
		int display();
	private:
		char *subject;
		char *desc;
		char *due_date;
		bool status;
		queue *bind_todo;
};


struct node
{
	binder *data;
	node *next;
};


class stack
{
	public:
		stack();
		~stack();
		int display();
		int push(binder &);
		int pop();
		int peek();
		
	private:
		node *head;
		int index;
};
