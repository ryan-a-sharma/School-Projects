//BST.cpp
#include "BST.h"
using namespace std;

//Ryan Sharma 
//CS 302
//Program 3
/**************************************************************************************************
This cpp file will implement the Node and BST class. The node has a shared_ptr<Animal> as the data
and a unique_ptr to left and right. As a result of having these unique_ptrs, there cannot be a
copy constructor since there are errors when trying to make an initialization list for left and
right.

The BST class has full support of insert, remove by key, display, and remove all. The root is a
unique_ptr to a Node. I've also implemented a copy constructor and an assignment operator for it
**************************************************************************************************/
Node::Node(): data(nullptr), left(nullptr), right(nullptr)
{}

/*
Node::Node(const Node & src): data(src.data), left(src.left), right(src.right)
{}
*/

Node::Node(const shared_ptr<Animal> & src): data(src), left(nullptr), right(nullptr)
{}

//simply returns a reference to the shared_ptr to an Animal
shared_ptr<Animal> & Node::get_data()
{
	return data;
}


unique_ptr<Node> & Node::get_left()
{
	return left;
}


unique_ptr<Node> & Node::get_right()
{
	return right;
}


//Uses the get_breed that each animal has which returns a string that is the name of the animal breed
//strings have comparisions operators overloaded so that the strings lexographical value is compared
//which is what we want
bool Node::breed_greater(const shared_ptr<Animal>& src) const
{
	return (data -> get_breed() > src -> get_breed());
}

bool Node::breed_less(const shared_ptr<Animal>& src) const
{
	return (data -> get_breed() < src -> get_breed());
}

bool Node::breed_equal(const shared_ptr<Animal>& src) const
{
	return (data -> get_breed() == src -> get_breed());
}

//Same thing for the name key
bool Node::name_greater(const shared_ptr<Animal> & src) const
{
	return (data -> get_name() > src -> get_name());
}

bool Node::name_less(const shared_ptr<Animal> & src) const
{
	return (data -> get_name() < src -> get_name());
}

bool Node::name_equal(const shared_ptr<Animal> & src) const
{
	return (data -> get_name() == src -> get_name());
}


//This function returns a dog_ptr by trying to dynamic cast the data.
//If not a Dog, throws the animal as an exception
shared_ptr<Dog> Node::is_dog() const
{
	shared_ptr<Dog> dog_ptr = dynamic_pointer_cast<Dog>(data);
	if(!dog_ptr) throw (data);
	return dog_ptr;
}

shared_ptr<Cat> Node::is_cat() const
{
	shared_ptr<Cat> cat_ptr = dynamic_pointer_cast<Cat>(data);
	if(!cat_ptr) throw (data);
	return cat_ptr;
}

shared_ptr<Monster> Node::is_monster() const
{
	shared_ptr<Monster> monster_ptr = dynamic_pointer_cast<Monster>(data);
	if(!monster_ptr) throw (data);
	return monster_ptr;
}


//sicne we have dynamically bound the display in the animal class to be virtual
//and data is a pointer to a derived class object, we know the right display will be called!
void Node::display() const
{
	data -> display();
}

//end of node class


//the BST class (binary search tree) organizes its nodes by the string breed data member for each animal

BST::BST(): root(nullptr)
{}


BST::BST(const BST & src)
{
	if(!src.root)
		root.reset();
	else
		copy(root, src.root);
}

//Copies the BST into another BST object. This may be useful to the client, so I've included it
void BST::copy(unique_ptr<Node> & dest, const unique_ptr<Node> & src)
{
	if(!src)
	{
		dest.reset();
		return;
	}

	unique_ptr<Node> temp(new Node(src -> get_data()));
	dest = move(temp);
	copy(dest -> get_left(), src -> get_left());
	copy(dest -> get_right(), src -> get_right());
}

//Assignment operator to go along with the copy constructor
BST & BST::operator = (const BST & src)
{
	if(this == & src)
		return * this;

	root.reset();
	copy(root, src.root);
	return * this;
}

//recursive wrapper function
void BST::insert(const shared_ptr<Animal>& src)
{
	//we should be able to always insert
	insert(root, src);
}

//Starts at the root, and traverses the tree to find the appropriate spot to insert
//the data. Since we have two keys, I'll have one primary key be the breed, and 
//if there is a matching breed, then it will move to the animal's name
void BST::insert(unique_ptr<Node>& root, const shared_ptr<Animal> & src)
{
	if(!root)
	{
		unique_ptr<Node> temp(new Node(src));
		root = move(temp);
		return;
	}

	if(root -> breed_greater(src)) insert(root -> get_left(), src);
	else if(root -> breed_less(src)) insert(root -> get_right(), src);
	else
	{	
		if(root -> name_greater(src)) insert(root -> get_left(), src);
		else insert(root -> get_right(), src);	
	}
}


//Find is a helper function that will return a unique_ptr reference to a Node with
//the matching key. Since we are in a BST, we want to assume that the key we are
//choosing is unique for each node. This may be especially true since botht the name
//and breed must match for the node to be returned
unique_ptr<Node> & BST::find(const string & breed_key, const string & name_key)
{
	//empty tree
	if(!root) throw (true);
	try
	{
		return find(root, breed_key, name_key, false);	//search the tree for the breed subtree, then search that for name
	}
	catch (string key)
	{
		//return nullptr;
		throw;
	}
}

unique_ptr<Node> & BST::find(unique_ptr<Node> & root, const string & breed_key, const string & name_key, bool found_breed)
{
	//since we checked for empty tree in wrapper, this means that we've hit the bottom without finding the key
	if(!root) 
	{
		if(found_breed) throw (name_key);
		else throw (breed_key);
	}

	//root is larger than key, we need to go left to smaller value
	if(root -> get_data() -> get_breed() > breed_key) return find(root -> get_left(), breed_key, name_key, false);

	//root is smaller than key, we need to go right to larger value
	else if(root -> get_data() -> get_breed() < breed_key) return find(root -> get_right(), breed_key, name_key, false);


	//we found a breed match since the previous conditions would just return if nothing was found
	//but the fact that we are here means that root is neither null, less than, or greater than, meaning it is equal to key


	//root is larger than key, we need to go left to smaller value
	if(root -> get_data() -> get_name() > name_key) return find(root -> get_left(), breed_key, name_key, true);

	//root is smaller than key, we need to go right to larger value
	else if(root -> get_data() -> get_name() < name_key) return find(root -> get_right(), breed_key, name_key, true);

	return root;
}

//will accept a string that will be a key to search for the animal breed name to remove
//Using the breed name instead of the actual name since that is what is being used as the key
//To insert in the BST
void BST::remove(const string & breed_key, const string & name_key)
{
	try {remove(find(breed_key, name_key));}
	catch (bool empty) {throw;}
	catch (string key) {throw;}
}

void BST::remove(unique_ptr<Node> & root)
{
	//     nullptr <-- node --> right
	if(!root -> get_left()) root = move(root -> get_right());	//if no left child, right child becomes parent

	//     left  <-- node --> nullptr
	else if(!root -> get_right()) root = move(root -> get_left());	//if no right child, left child becomes parent

	//  left <-- node --> right
	else
	{
		//find the inorder successor (smallest value in right subtree) and switch it with root of subtree
		shared_ptr<Animal> successor = get_successor(root -> get_right());
		remove(successor -> get_breed(), successor -> get_name());
		root -> get_data() = successor;
	}

	return;
}


//This is a helper function for the remove to find and remove the inorder successor
//this method specifically returns the inorder successor in a tree, but we will
//call it passing in root's right, effectively returning the inorder successor in the right subtree
shared_ptr<Animal> & BST::get_successor(unique_ptr<Node> & root) const
{
	if(!root -> get_left())	//nothing smaller than this!
	{
		//return root;
		return root -> get_data();
	}

	return get_successor(root -> get_left());		//Go to the smaller side!
}

//recursive wrapper function that starts traversal at the root.
void BST::display() const
{
	if(!root) throw true;
	display(root);
}

//This is inorder traversal, so we start at the farthest left and go to the parent
//And then right sibling if there is one, then to the parent again, and so on so that the data
//is printed alphabetically by key, which is the breed name
void BST::display(const unique_ptr<Node> & root) const
{
	if(!root) return; //when we've reached the bottom of the tree, start unwinding
	display(root -> get_left());	//go to the left most Node (first alphabetically)
	root -> display();		//display the parent which is next in order
	cout << endl;
	display(root -> get_right());	//now display the right sibling which is last
}


//remove all wil simply remove everything from the tree. Since by the end of remove all the tree
//should be empty, there is no need to throw any errors if the tree is already empty
//also, since we are using smart pointers, we can just reset the root to nullptr, and trust that
//the rest of the tree will destroy itself
void BST::remove_all()
{
	root.reset();
}
