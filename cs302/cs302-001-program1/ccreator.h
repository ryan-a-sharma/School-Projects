//ccreator.h
#pragma once
#include "Celebrity.h"
#include <vector>
#include <array>

using std::vector;
using std::array;

const int PERCENT = 100;		//For calculating member discount
/**************************************************************************************************

**************************************************************************************************/

class ccreator: public Celebrity
{
	public:
		ccreator();
		ccreator(const string & mk_name, const string & mk_merch, float mk_cost, bool mk_member, float mk_mmbr_dsc);
		void set_merch(const string & mk_merch);
		void set_cost(float mk_cost);
		void set_member(const string & mk_member);
		void set_mmbr_dsc(float mk_mmbr_dsc);
		bool is_name(const string & key) const;	
		void display() const;
		bool is_member() const;
		//~ccreator();
		
	private:
		string merch;
		float cost;
		bool member;
		float mmbr_dsc;	//discount if you are a member of the content creator community 
				//(ie. you subscribe to them on YouTube)
};



class ccreatorNode: public ccreator
{
	public:
		ccreatorNode();
		ccreatorNode(const string & mk_name, const string & mk_merch, float mk_cost, bool mk_member, float mk_mmbr_dsc);
		ccreatorNode *& get_next();
		void set_next(ccreatorNode * mk_next);
		void display() const;
		//bool is_ccreator(const string & key) const;
		
	private:
		ccreatorNode * next;
};


class ccreatorCLL	//Content Creator Circular Linked List
{
	public:
		ccreatorCLL();
		bool find_ccreator(const string & key) const;
		int rm_ccreator(const string & key);
		int rm_all();
		void mk_ccreator(const string & mk_name, const string & merch, float mk_cost, bool mk_member, float mk_mmbr_dsc);
		int display_all() const;
		int display_ccreator(const string & key) const;
		ccreatorCLL(const ccreatorCLL & src);
		ccreatorCLL & operator=(const ccreatorCLL & src);
		~ccreatorCLL();
	
	private:
		ccreatorNode * rear;
		
		bool find_ccreator(ccreatorNode * rear, const string & key) const;
		int rm_ccreator(ccreatorNode *& rear, const string & key);
		int rm_all(ccreatorNode *& rear);
		int display_all(ccreatorNode * rear) const;
		int display_ccreator(ccreatorNode * rear, const string & key) const;
		void copy(ccreatorNode *& dest, ccreatorNode * src, ccreatorNode * src_rear);
};
