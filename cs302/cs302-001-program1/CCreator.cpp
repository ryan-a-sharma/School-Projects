//ccreator.cpp
#include "ccreator.h"
using namespace std;


/******************************************************************************
******************************************************************************/

//--------------------------------ccreator-------------------------------------

ccreator::ccreator(): Celebrity(""), cost(0.00), member(false), mmbr_dsc(0.00)
{}

ccreator::ccreator(const string & mk_name, const string & mk_merch, float mk_cost, bool mk_member, float mk_mmbr_dsc):
	Celebrity(mk_name), merch(mk_merch), cost(mk_cost), member(mk_member), mmbr_dsc(mk_mmbr_dsc)

{}


void ccreator::set_merch(const string & mk_merch)
{
	merch = mk_merch;
}


void ccreator::set_cost(float mk_cost)
{
	cost = mk_cost;
}


void ccreator::set_member(const string & mk_member)
{
	member = mk_member == "yes";
}


void ccreator::set_mmbr_dsc(float mk_mmbr_dsc)
{
	mmbr_dsc = (PERCENT - mk_mmbr_dsc)/ PERCENT;
}


bool ccreator::is_name(const string & key) const
{
	return Celebrity::is_name(key);
}


void ccreator::display() const
{

	Celebrity::display();
	cout << merch << " for sale ($" << cost << ")... members get " << mmbr_dsc << "% off!";
	if(member)
		cout << "thank you for being a member!!! new cost: $" << (cost*mmbr_dsc);
	cout << endl << endl << endl;
}


bool ccreator::is_member() const
{
	return member;
}
//end ccreator methods
//-----------------------------------------------------------------------------

//---------------------------------ccreatorNode--------------------------------------

ccreatorNode::ccreatorNode(): next(nullptr)
{}


ccreatorNode::ccreatorNode(const string & mk_name, const string & mk_merch, float mk_cost, bool mk_member, float mk_mmbr_dsc):
	ccreator(mk_name, mk_merch, mk_cost, mk_member, mk_mmbr_dsc), next(nullptr)
{}


ccreatorNode *& ccreatorNode::get_next()
{
	return next;
}


void ccreatorNode::set_next(ccreatorNode * mk_next)
{
	next = mk_next;
}


void ccreatorNode::display() const
{
	ccreator::display();
}

/*
ccreatorNode::~ccreatorNode()
{
	next = nullptr;
}	

bool ccreatorNode::is_ccreator(const string & key) const
{
	return ccreator::is_name(key);
}*/
//end ccreatorNode methods
//-----------------------------------------------------------------------------

//--------------------------------ccreatorCLL----------------------------------------

ccreatorCLL::ccreatorCLL(): rear(nullptr)
{}


bool ccreatorCLL::find_ccreator(const string & key) const
{
	return find_ccreator(rear, key);
}

bool ccreatorCLL::find_ccreator(ccreatorNode * rear, const string & key) const
{
	if(rear == this -> rear)
		return false;

	if(rear -> is_name(key))
		return true;
	
	return find_ccreator(rear -> get_next(), key);
}

		
int ccreatorCLL::rm_ccreator(const string & key)
{
	if(!rear)
		return 0;
	
	ccreatorNode * temp = rear -> get_next();
	rear -> set_next(nullptr);

	return rm_ccreator(temp, key);
}

int ccreatorCLL::rm_ccreator(ccreatorNode *& rear, const string & key)
{
	if(!rear)
		return 0;
	
	int count = 0;
	count = rm_ccreator(rear -> get_next(), key);
	if(rear -> is_name(key))
	{
		ccreatorNode * hold = rear -> get_next();
		delete rear;
		rear = hold;
		++count;
	}	

	if(rear && !rear -> get_next())
		this -> rear = rear;
	
	if(rear)
		this -> rear -> set_next(rear);

	return count;
}


int ccreatorCLL::rm_all()
{
	if(!rear)
		return 0;

	ccreatorNode * first = rear -> get_next();
	rear -> set_next(nullptr);
	rear = first;
	return rm_all(rear);
}

int ccreatorCLL::rm_all(ccreatorNode *& rear)
{
	if(!rear)
		return 0;
			
	int count = 0;
	count = 1 + rm_all(rear -> get_next());
	delete rear;
	rear = nullptr;
	return count;

}

void ccreatorCLL::mk_ccreator(const string & mk_name, const string & mk_merch, float mk_cost, bool mk_member, float mk_mmbr_dsc)
{
	ccreatorNode * new_ccreator = new ccreatorNode(mk_name, mk_merch, mk_cost, mk_member, mk_mmbr_dsc);

	if(!rear)
		rear = new_ccreator;

	else
		new_ccreator -> set_next(rear -> get_next());

	rear -> set_next(new_ccreator);
}


int ccreatorCLL::display_all() const
{
	if(!rear)
		return 0;

	return display_all(rear -> get_next());
}

int ccreatorCLL::display_all(ccreatorNode * rear) const
{
	if(rear == this -> rear)
	{
		rear -> display();
		return 1;
	}
	
	rear -> display();
	return 1 + display_all(rear -> get_next());
}
		

int ccreatorCLL::display_ccreator(const string & key) const
{
	if(!rear)
		return 0;

	return display_ccreator(key);
}

int ccreatorCLL::display_ccreator(ccreatorNode * rear, const string & key) const
{
	if(rear == this -> rear)
	{
		if(rear -> is_name(key))
			return 1;
		
		return 0;
	}
	
	if(rear -> is_name(key))
		return 1;

	return display_ccreator(rear -> get_next(), key);
}


ccreatorCLL::ccreatorCLL(const ccreatorCLL & src): rear(nullptr) 
{
	if(!src.rear)
	{
		cout << "\nfailed\n";
		return;
	}
	
	copy(rear, src.rear -> get_next(), src.rear);
}

void ccreatorCLL::copy(ccreatorNode *& dest, ccreatorNode * src, ccreatorNode * src_rear)
{
	if(!src)
		return;

	ccreatorNode * temp = new ccreatorNode(*src);
	
	if(!dest)
		temp -> set_next(temp);

	else
		temp -> set_next(dest -> get_next());

	dest = temp;
	
	if(src == src_rear)
	{
		rear = dest;
		return;
	}

	copy(dest -> get_next(), src -> get_next(), src_rear);	
}


ccreatorCLL & ccreatorCLL::operator=(const ccreatorCLL & src)
{
	if(this == &src)
		return * this;

	rm_all();

	copy(rear, src.rear -> get_next(), src.rear);

	return * this;
}


ccreatorCLL::~ccreatorCLL()
{
	rm_all();
}
//end ccreatorCLL methods
//-----------------------------------------------------------------------------	

//=========================== End ccreator.cpp ================================
