//DLL.tpp
#ifndef DLL_TPP
#define DLL_TPP
#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

/**************************************************************************************************
Includes functions for the DLL template data structure and node template class
**************************************************************************************************/

//-------------------------------------------- Node ---------------------------------------------//

/***********
constructors
***********/

template <typename T>
Node<T>::Node(): next(nullptr), previous(nullptr)
{}


template <typename T>
Node<T>::Node(const Node<T> & src): data(src.data), next(src.next), previous(src.previous)
{}


template <typename T>
Node<T>::Node(const T & src): data(src), next(nullptr), previous(nullptr)
{}


/************
get functions
************/

template <typename T>
typename Node<T>::node_ptr & Node<T>::get_next()
{
	return next;
}


template <typename T>
typename Node<T>::node_ptr & Node<T>::get_previous()
{
	return previous;
}


template <typename T>
T Node<T>::get_data() const
{
	return data;
}


/************
set functions
************/

template <typename T>
void Node<T>::set_next(node_ptr src)
{
	next = src;
	//return next;
}

template <typename T>
void Node<T>::set_previous(node_ptr src)
{
	previous = src;
	//return previous;
}

/*********
operator +
*********/

/*
template <typename T>
Node<T> *& operator + (const Node<T> & op1, const int op2)
{
	if(op2 < 1) throw "expected a number above 0";
	if(!op1) throw "nothing found after this item";
	
	Node<T> * return_val = new Node<T>(op1);
	for(int i = 0; i < op2; ++i)
	{
		if(return_val -> get_next())
			return_val = return_val -> get_next();
		else
		{
			i = op2;
			return_val = nullptr;
		}
	}

	return return_val;
}
*/

//-----------------------------------------------------------------------------------------------//

//-------------------------------------------- DLL ----------------------------------------------//

template <typename T>
DLL<T>::DLL(): head(nullptr), tail(nullptr)
{}


template <typename T>
DLL<T>::DLL(const DLL<T> & src)
{
	if(!src.head || !src.tail)
	{
		head = nullptr;
		tail = nullptr;
	}

	else
		copy(head, src.head);
}


template <typename T>
DLL<T>::~DLL()
{
	destroy(head);
}


template <typename T>
void DLL<T>::copy(node_ptr & dest, const node_ptr & src)
{
	if(!src)
	{
		dest = nullptr;
		this -> tail = new node_t(src -> get_previous());
		return;
	}

	dest = new node_t(*src);
	//return copy(dest + 1, src + 1);
	return copy(dest -> get_next(), src -> get_next());
}


template <typename T>
void DLL<T>::clear()
{
	destroy(head);
}

template <typename T>
void DLL<T>::destroy(node_ptr & head)
{
	if(!head)
		return;
	
	//destroy(head + 1);
	destroy(head -> get_next());
	delete head;
	head = nullptr;
	return;
}


template <typename T>
DLL<T> & DLL<T>::operator = (const DLL<T> & src)
{
	if(this == &src)
		return * this;

	//clear();
	destroy(head);	
	copy(head, src.head);

	return * this;
}


template <typename T>
DLL<T> & DLL<T>::operator += (const T & src)
{
	node_ptr temp(new node_t(src));
	if(!head || !tail)
	{
		head = temp;
		tail = temp;
	}
	
	else
	{
		//tail + 1 = temp;
		//temp - 1 = tail;
		tail -> set_next(temp);
		temp -> set_previous(tail);
		tail = temp;
	}
	
	return * this;
}


template <typename T>
DLL<T> & DLL<T>::operator -= (const T & src)
{
	if(!remove(head, src)) throw "could not find ";
	return * this;
}


template <typename T>
int DLL<T>::remove(node_ptr & head, const T & src)
{
	if(!head)
		return 0;
	
	int x = remove(head -> get_next(), src);
	if(head -> get_data() == src)
	{
		node_ptr xx = head;
		if(head -> get_next())
		{
			head -> get_next() -> set_previous(head -> get_previous());
			//head -> get_next() -> get_previous() = head -> get_previous();
		}

		if(head -> get_previous())
		{
			head -> get_previous() -> set_next(head -> get_next());
			//head -> get_previous() -> get_next() = head -> get_next();
		}

		if(head && !head -> get_previous())
		{
			//++head
			head = head -> get_next();
		}
		
		++x;
		delete xx;	
	}

	return x;
}
		

template <typename T>
DLL<T> DLL<T>::operator + (const T & src) const
{
	DLL<T> temp_dll(new DLL<T>(*this));

	return (temp_dll += src);
}


template <typename T>
DLL<T> DLL<T>::operator - (const T & src) const
{
	DLL<T> temp_dll(new DLL<T>(this));
	
	return (temp_dll -= src);
} 

template <typename T>
ostream & operator << (ostream & out, const DLL<T> & op1)
{
	if(!op1.head) throw "nothing to see here...";
	
	Node<T> * current = op1.head;
	while(current)
	{
		out << current -> get_data();
		if(current -> get_next()) out << "\n\n\t|\n\tv\n\n";
		//++current;
		current = current -> get_next();
	}

	return out;
}


template <typename T>
void DLL<T>::step_display() const
{	
	if(!head) throw "nothing to see here...";

	string stall;

	Node<T> * current = head;
	while(stall != "!")
	{	
		if(!current)
		{
			system("clear");
			cout << "You've reached the end!\n";
			stall = "!";
		}

		else
		{
			cout << current -> get_data() << "\n\n\ntype anything + Enter to continue\ntype ! + Enter to return home\n";
			cin >> stall;
			cin.ignore(100, '\n');
			//++current;
			current = current -> get_next();
			system("clear");
		}
	}
}
//-----------------------------------------------------------------------------------------------//

#endif
