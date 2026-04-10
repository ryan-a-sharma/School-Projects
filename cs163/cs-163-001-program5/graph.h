#include <iostream>
#include <cstring>
#include <cctype>
#include <vector>
#include <string>
#include <memory>
using namespace std;
const int MAX_TAKS = 20;
//Vertex struct which is a step in the plan with a head pointer to LLL of nodes
struct vertex
{
	string task;
	struct node *head;
	int visited;
};


//Node struct
struct node
{
	vertex *adjacent;
	node *next;
};


class graph
{
	public:
		graph();
		int insert_vertex(char task_to_add[]);
		int insert_edge(int dest_index, int source_index);
		int display_all();
		int display_index();
		~graph(); //DFT = depth first traversal


	private:
		vector <vertex> adjacency_list;
};
