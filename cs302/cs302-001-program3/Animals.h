//Animals.h
#pragma once
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <string>
#include <list>
using std::istream;
using std::string;
using std::list;

//Ryan Sharam
//CS 302
//Program 3
/**************************************************************************************************
The ABC is the animal class that has some virtual functions that deal with an animals data
Each of the derived classes have these functions
Each animal's is_friendly function relies also on global constants defined below
The is_friendly relies on temprament, and the reasoning is, the more moody the animal, the lower
the temprament level is on a scale of 1 - 10, so a more dangerous animal is considered not 
friendly with a higer temprament than a less dangerous animal with a lower temprament
**************************************************************************************************/

const int ANIMAL_CARE = 5;
const int DOG_CARE = 5;
const int CAT_CARE = 2;
const int MONSTER_CARE = 8;

const int ANIMAL_TEMPERAMENT = 4;
const int DOG_TEMPERAMENT = 3;
const int CAT_TEMPERAMENT = 2;
const int MONSTER_TEMPERAMENT = 8;

const int ANIMAL_MASS = 25;
const int DOG_MASS = 25;
const int CAT_MASS = 5;
const int MONSTER_MASS = 100;

class Animal	//hub
{
	public:
		Animal();
		Animal(string, string, int, int, list<string>, int);
		//virtual void display() const = 0;
		virtual string get_breed() const;
		virtual string get_name() const;
		virtual void display() const;
		//virtual bool is_cared(const int) const = 0;
		virtual bool is_cared() const = 0;
		//virtual bool is_obese(const int) const = 0;
		//virtual bool is_obese(const int) const;
		//virtual bool is_friendly() const = 0;
		virtual bool is_friendly() const = 0;
		virtual bool good_mass() const;
		//virtual special_function();
		virtual ~Animal();

	protected:
		string name;
		string breed;
		int care_level;
		int temperament;
		list<string> characteristics;
		//string characteristics;
		int mass;
};


class Dog: public Animal
{
	public:
		Dog();
		Dog(string, string, int, int, list<string>, int, list<string>);
		string get_breed() const;
		string get_name() const;
		void display() const;
		bool is_cared() const;
		//bool is_obese(const int) const;
		bool is_friendly() const;
		bool good_mass() const;
		void teach_tricks(const string &);
		friend istream & operator >> (istream &, Dog &);
		~Dog();

	private:
		list<string> tricks;
};


class Cat: public Animal
{
	public:
		Cat();
		Cat(string, string, int, int, list<string>, int, int);
		string get_breed() const;
		string get_name() const;
		void display() const;
		bool is_cared() const;
		//bool is_obese(const int) const;
		bool is_friendly() const;
		bool good_mass() const;
		bool is_away() const;
		friend istream & operator >> (istream &, Cat &);
		~Cat();

	private:
		int energy;
};


class Monster: public Animal
{
	public:
		Monster();
		Monster(string, string, int, int, list<string>, int, bool);
		string get_breed() const;
		string get_name() const;
		void display() const;
		bool is_cared() const;
		//bool is_obese(const int) const;
		bool is_friendly() const;
		bool good_mass() const;
		void fly() const;
		friend istream & operator >> (istream &, Monster &);
		~Monster();

	private:
		bool wings;
};
