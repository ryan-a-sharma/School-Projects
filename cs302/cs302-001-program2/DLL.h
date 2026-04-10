//DLL.H
#ifndef DLL_H
#define DLL_H
#include <memory>
using std::unique_ptr;
using std::ostream;

template <typename T> class Node;  // pre-declare the template class itself
//template <typename T> Node<T> *& operator + (const Node<T> &, const int);
//template <typename T> ostream & operator << (ostream &, const Node<T> &);


template <typename T>
class Node
{
	public:
		typedef Node<T> node_t;
		typedef node_t * node_ptr;

		Node();
		Node(const node_t &);
		Node(const T &);

		node_ptr & get_next();
		node_ptr & get_previous();
		
		//friend node_ptr & operator + <> (const node_t &, const int);
		//friend ostream & operator << <> (ostream &, const Node<T> &);

		void set_next(node_ptr);
		void set_previous(node_ptr);
		
		T get_data() const;
	
	protected:
		T data;	
		node_ptr next;
		node_ptr previous;
};


template <typename T> class DLL;  // pre-declare the template class itself
template <typename T> ostream & operator << (ostream &, const DLL<T> &);


template <typename T>
class DLL
{
	public:
		typedef Node<T> node_t;
		typedef node_t * node_ptr;

		DLL();
		DLL(const DLL<T> & src);
		~DLL();

		DLL<T> & operator = (const DLL<T> &);
		DLL<T> & operator += (const T &);
		DLL<T> & operator -= (const T &);

		DLL<T> operator + (const T &) const; 
		DLL<T> operator - (const T &) const; 

		friend ostream & operator << <> (ostream &, const DLL<T> &);
		
		//This is an odd function, because for the sake of this program, it is doing things
		//The client should do... but its more efficient to do it here
		void step_display() const;
		void clear();
		
	private:
		node_ptr head;
		node_ptr tail;

		void copy(node_ptr &, const node_ptr &);
		void destroy(node_ptr &);
		int remove(node_ptr &, const T &);
};


#include "DLL.tpp"
#endif
