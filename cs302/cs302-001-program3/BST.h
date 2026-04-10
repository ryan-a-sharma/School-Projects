//BST.h
#pragma once
#include "Animals.h"
#include <memory>
using std::shared_ptr;
using std::unique_ptr;


//Ryan Sharam
//CS 302
//Program 3
/**************************************************************************************************
The Node class has a shared_ptr to an animal, and unique pointers to left and right children
As such the getter functions return references to the smart pointer type of the data member used
The BST class has a unique pointer to a Node that will be the root. Specifications for each method
are in BST.cpp
**************************************************************************************************/

class Node
{
	public:
		Node();
		Node(const shared_ptr<Animal> &);
		
		shared_ptr<Animal> & get_data();
		unique_ptr<Node> & get_left();
		unique_ptr<Node> & get_right();
		
		bool breed_greater (const shared_ptr<Animal>&) const;
		bool breed_less (const shared_ptr<Animal>&) const;
		bool breed_equal(const shared_ptr<Animal>& src) const;
		
		bool name_greater (const shared_ptr<Animal>&) const;
		bool name_less (const shared_ptr<Animal>&) const;
		bool name_equal(const shared_ptr<Animal>& src) const;
		
		shared_ptr<Dog> is_dog() const;
		shared_ptr<Cat> is_cat() const;
		shared_ptr<Monster> is_monster() const;
		
		void display() const;

	private:
		shared_ptr<Animal> data;
		unique_ptr<Node> left;
		unique_ptr<Node> right;
};


class BST
{
	public:
		BST();
		BST(const BST &);
		BST & operator = (const BST & src);
		void insert(const shared_ptr<Animal>& data);
		unique_ptr<Node> & find(const string &, const string &);
		void remove(const string &, const string &);
		void display() const;
		void remove_all();
		

	private:
		unique_ptr<Node> root;

		void copy(unique_ptr<Node> &, const unique_ptr<Node> &);
		void insert(unique_ptr<Node> &, const shared_ptr<Animal> &);
		unique_ptr<Node> & find(unique_ptr<Node> &, const string &, const string &, bool);
		void remove(unique_ptr<Node> &);
		shared_ptr<Animal> & get_successor(unique_ptr<Node> &) const;
		void display(const unique_ptr<Node> &) const;
		//void remove_all(unique_ptr<Node> &);
};

