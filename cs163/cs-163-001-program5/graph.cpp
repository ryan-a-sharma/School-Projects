#include "graph.h"

graph::graph() {}

graph::~graph()
{
	int size = adjacency_list.size();
	for(int i = 0; i < size; ++i)
	{
		if(!adjacency_list[i].visited)
		{
			adjacency_list[i].visited = 1;
			node* temp = adjacency_list[i].head;
			while(temp)
			{
				vertex *adjacent_vertex = temp -> adjacent;
				
				node* hold = temp;
				temp = temp -> next;
				delete hold;

				if(!adjacent_vertex -> visited)
				{
					node* adjacent_head = adjacent_vertex -> head;
					while(adjacent_head)
					{
						node *adjacent_temp = adjacent_head;
						adjacent_head = adjacent_head -> next;
						delete adjacent_temp;
					}
				}
			}
		}
	}
}	//DFT = depth first traversal


int graph::insert_vertex(char to_add[])
{
	vertex new_vertex;
	new_vertex.task = to_add;
	new_vertex.head = nullptr;
	new_vertex.visited = 0;
	adjacency_list.push_back(new_vertex);

	return 0;
}

int graph::display_all()
{
	if(adjacency_list.empty()) return 0;
	int length = adjacency_list.size();
	for(int i = 0; i < length; ++i)
	{
		cout << "[" << adjacency_list[i].task << "]";
		node *hold = adjacency_list[i].head;
		while(hold)
		{
			cout << " -> " << hold -> adjacent -> task;
			hold = hold -> next;
		}
		cout << endl;
	}


	return 1;
}

int graph::display_index() //helper function for inserting an edge
{	
	int length = adjacency_list.size();
	for(int i = 0; i < length; ++i) cout << i << "\t" << adjacency_list[i].task << endl;
	return adjacency_list.size();
}

int graph::insert_edge(int source, int dest)
{
	if(adjacency_list.empty()) return 0;
	int max_index = adjacency_list.size();
	if(source < 0 || dest < 0 || adjacency_list[source].task.empty() || adjacency_list[dest].task.empty()
			|| source >= max_index || dest >= max_index || source == dest) return 0;

	if(adjacency_list[dest].task == adjacency_list[source].task) return 0;

	node *hold = adjacency_list[source].head;
	while(hold)
	{
		if(hold -> adjacent -> task == adjacency_list[dest].task) return 0;
		hold = hold -> next;
	}

	///*
	node *edge = new node();
	edge -> adjacent = &adjacency_list[dest];
	edge -> next = adjacency_list[source].head;
	adjacency_list[source].head = edge;
	//*/

	/*
	   node *hold = move(adjacency_list[source].head);
	   adjacency_list[source].head = new node;
	   adjacency_list[source].head -> next = move(hold);

	   adjacency_list[source].head -> adjacent.push_back(adjacency_list[dest]);
	 */
	return 1;
}
