#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <assert.h>

#define MAX_LINE_LEN 1000

typedef struct node_s {
	char *str;
	struct node_s *prev;
	struct node_s *next;
} node_t;

typedef struct llist_s {
	node_t *first;
	node_t *last;
} llist_t;

node_t *new_node(char *);
void insert_node(llist_t *, char *);
void walk_forward(llist_t *);
void walk_reverse(llist_t *);
void free_list(llist_t *);

node_t * new_node(char *str)
{
	// 1. Allocate a new node
	node_t *node = malloc(sizeof(node_t));
	// 2. Assign values to all of its data members.
	node -> str = malloc(strlen(str) + 1);
    	strcpy(node->str, str);

	node -> prev = NULL;
	node -> next = NULL;

	// Leaving these in your code will help make sure you've correctly
	// allocated a new node and assigned values to its data members.
	// alocate and assign before these statements.
	assert(node != NULL);
	assert(node->next == NULL);
	assert(node->prev == NULL);
	//assert(node->str != str);
	
	// 3. return the new node
	return node;
}

void insert_node(llist_t *list, char *str)
{
	// 1. Allocate a new node by calling new_node()
	node_t *node = new_node(str);
	// 2. Insert the new node into the ordered linked list at the correct
	//    location

	//empty list
	if (list->last == NULL)
	{
		list->first = node;
		list->last = node;
	}


	//not empty list
	else
	{
		//hold on to first node
		node_t *current = list->first;

		int i = 1; //tracker for when a location for the node has been found and added node
		while (current != NULL && i) 
		{
			if (strcmp(current->str, node->str) > 0) //tests if node -> str comes before the current node 
			{
				//If the above condition is met...
				//This is the case of the first node in the list
				if (current->prev == NULL) 
				{
					list->first = node; //make the first node be the node str
				} 
				
				//if it is not the first node...
				else 
				{
					//The node before current points to this node, instead of current
					current->prev->next = node;
				}
				
				node->prev = current->prev; //since we are inserting before current, set the
							    //pointers of node to currents pointers
			
				node->next = current;	//current comes after the node, determined by the strcmp
				current->prev = node;	//current comes after the node, determined by the strcmp

				i = 0; //indicates a node has been inserted
			} 


			else if (current == list->last) //if we are at the end of the list...
			{
				// Insert at the end of the list
				current->next = node;
				node->prev = current;
				list->last = node; //update last
				i = 0; //indicates a node was added
			}

			current = current->next; //continue to traverse the list
		}
	}
}

void walk_forward(llist_t *list)
{
	// 1. Print "--- forward ---\n"
	printf("--- forward ---\n");
	// 2. Walk forward through the list printing the string for each
	//    node in the list. These should all be in increasing order.
	node_t *node = list->first;
	while(node)
	{
		printf("%s", node->str);
		node = node->next;
	}
	// 3. Print a newline
	printf("\n");
}

void walk_reverse(llist_t *list){
	// 1. Print "--- reverse ---\n"
	printf("--- reverse ---\n");
	// 2. Walk backward through the list printing the string for each
	//    node in the list. These should all be in decreasing order.
	node_t *node = list->last;
	while(node)
	{
		printf("%s", node->str);
		node = node->prev;
	}
	// 3. Print a newline
	printf("\n");
}

void free_list(llist_t *list)
{
	// 1. walk through the list and free all allocated memory

	node_t *node = list->first;
	while(node != NULL)
	{
		node_t *tmp = node->next;
		free(node->str);
		free(node);
		node = tmp;
	}
	list->first = list->last = NULL;
	// Leaving these in your code will make sure you've set the
	// first and last pointers to NULL. It does not make sure you've
	// deallocated all the memory. Free all memory before the following
	// statements.
	assert(list->first == NULL);
	assert(list->last == NULL);
}

int
//main(int argc, char *argv[])
main(void)
{
	llist_t list = {NULL, NULL};

//#define TESTING
#ifdef TESTING
	// This chunk of code will give you a short test to make sure
	// you can insert nodes into the ordered linked list correctly.
	// It does NOT read any input from stdin.

	insert_node(&list, "y\n");
	insert_node(&list, "b\n");
	insert_node(&list, "x\n");
	insert_node(&list, "a\n");
	insert_node(&list, "c\n");
	insert_node(&list, "z\n");
	/*
	assert(strcmp(list.first->str, "a") == 0);
	assert(strcmp(list.first->next->str, "b") == 0);
	assert(strcmp(list.first->next->next->str, "c") == 0);
	assert(strcmp(list.first->next->next->next->str, "x") == 0);

	assert(strcmp(list.last->str, "z") == 0);
	assert(strcmp(list.last->prev->str, "y") == 0);
	assert(strcmp(list.last->prev->prev->str, "x") == 0);
	assert(strcmp(list.last->prev->prev->prev->str, "c") == 0);
	*/
#else //TESTING
	char buf[MAX_LINE_LEN] = {0};
	// 1. Iterate through the input (stdin) and insert nodes into the
	//    ordered linked list. No input string will exceed 1000 characters
	//    in length
	
	while(fgets(buf, MAX_LINE_LEN, stdin)){insert_node(&list, buf);}

#endif //TESTING

	// 2. Walk forward through the list, by calling walk_forward()
	walk_forward(&list);
	// 3. Walk backward through the list, by calling walk_reverse()
	walk_reverse(&list);
	// 4. Free all allocated memory, by calling free_list()
	free_list(&list); 

	// After you've freed all the memory, these will make sure the
	// first and last pointers are set to NULL.
	assert(list.first == NULL);
	assert(list.last == NULL);

	return EXIT_SUCCESS;
}
