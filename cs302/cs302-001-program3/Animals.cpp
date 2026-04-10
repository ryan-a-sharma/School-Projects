//Animals.cpp
#include "Animals.h"
#include "exceptions.h"
#include "art.h"
using namespace std;

//Ryan Sharma 
//CS 302
//Program 3
/**************************************************************************************************
This is the implementation of the Animal abstract base class functions as well as its derived
class' methods. All methods are virtual besides for certain ones that have something to do with the
derived's unique data members.
**************************************************************************************************/

//Animal class, this is where we used virtual for the display, is_cared, and is_friendly functions
Animal::Animal(): care_level(0), temperament(false)
{}

//constructor that takes arguments (not used)
Animal::Animal(string _name, string _breed, int _care_level, int _temperament, list<string> _characteristics, int _mass):
	name(_name), breed(_breed), care_level(_care_level), temperament(_temperament), characteristics(_characteristics), mass(_mass)
{}

//returns the breed, which will be used in the BST class for insertion and searching
string Animal::get_breed() const
{
	return breed;
}

string Animal::get_name() const
{
	return name;
}

//displays all of the fields every animal should have
void Animal::display() const
{
	cout << "________________\n";
	cout << "name: " << name << endl;
	cout << "breed: " << breed << endl;
	cout << "care level (1 - 10): " << care_level << endl;
	cout << "temperament (1 - 10): " << temperament << endl;
	cout << "\ncharacteristics: ";
	if(characteristics.empty()) cout << "not specified\n";
	else
	{
		cout << endl;
		for(auto itr = characteristics.begin(); itr != characteristics.end(); ++itr)
		{
			cout << *itr << endl;
		}
		cout << endl;
	}
	cout << "mass: " << mass << endl;
}


//returns if the care level for this animal is at least the global constant for animal care
bool Animal::is_cared() const
{
	return (care_level >= ANIMAL_CARE);
}

//If the temperament for this animal is higher (the higher the friendlier), than the base line
//The animal is considered friendly. The baseline value is dependant on my perception of the animal's danger level if they
//were to become hostile
bool Animal::is_friendly() const
{
	return (temperament > ANIMAL_TEMPERAMENT);
}

//returns if the mass of the animal is healthy as defined per the global constant
bool Animal::good_mass() const
{
	return (mass <= ANIMAL_MASS);
}

//destructor blank because no dynamic memory allocated
Animal::~Animal()
{}


// Next is the Dog class, which has a unique property for the tricks you can teach the dog
Dog::Dog(): Animal() 
{}


Dog::Dog(string _name, string _breed, int _care_level, int _temperament, list<string> _characteristics, int _mass, list<string> _tricks):
	Animal(_name, _breed, _care_level, _temperament, _characteristics, _mass), tricks(_tricks)
{}

//The base class works just fine for returning the breed, which all derived classes will have
string Dog::get_breed() const
{
	return Animal::get_breed();
}

string Dog::get_name() const
{
	return Animal::get_name();
}

//uses the animal's display, but also prints that it is a dog and also prints a list of tricks
//Note that this could be an overloaded insertion operator, but it is simpler to just call
//Animal::display() I will do this for the other derived display functions
void Dog::display() const
{
	cout << "Dog\n";
	Animal::display();

	cout << "\ntricks: ";
	if(tricks.empty()) cout << "none\n";

	else
	{
		cout << endl;
		for(auto itr = tricks.begin(); itr != tricks.end(); ++itr)
		{
			cout << *itr << endl;
			//--itr;
		}
	}	
	cout << "________________\n\n";
}


bool Dog::is_cared() const
{
	return (care_level >= DOG_CARE);
}


bool Dog::is_friendly() const
{
	return (temperament > DOG_TEMPERAMENT);
}


bool Dog::good_mass() const
{
	return (mass <= DOG_MASS);
}

//accepts a string to teach a dog tricks. This method can be repetative and promt
//but that would be better suited to be a client specification
void Dog::teach_tricks(const string & _trick)	//calling this _trick instead of new_trick to maintain consistency
{
	tricks.push_back(_trick);
}

//extraction operator that is interactive in that it will also ask the user to add as many characteristics and
//tricks as they would like
istream & operator >> (istream & in, Dog & _dog)
{
	cout << "name: ";
	in >> _dog.name;
	in.ignore(100, '\n');
	cout << "breed: ";
	in >> _dog.breed;
	in.ignore(100, '\n');

	cout << "care level (1 - 10): ";
	in >> _dog.care_level;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("care level");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_dog.care_level > 10 || _dog.care_level < 1) throw (_dog.care_level);
	in.ignore(100, '\n');

	cout << "temperament (1 - 10): ";
	in >> _dog.temperament;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("temperament");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_dog.temperament > 10 || _dog.temperament < 1) throw (_dog.temperament);
	in.ignore(100, '\n');


	string _characteristic;
	char agree {'\0'};
	do
	{
		cout << "add a characterisic? (y / n): ";
		cin >> agree;
		cin.ignore(100, '\n');
		if(agree == 'y')
		{
			cout << "characteristic: ";
			in >> _characteristic;
			in.ignore(100, '\n');
			_dog.characteristics.push_back(_characteristic);
		}
	} while(agree == 'y');

	cout << "mass (must be at least 1kg): ";
	in >> _dog.mass;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("mass");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number that is at least 1 in this field\n");
		throw (err);
	}
	if (_dog.mass < 1) throw (_dog.mass);
	in.ignore(100, '\n');

	string _trick;
	do
	{
		cout << "add a trick? (y / n): ";
		cin >> agree;
		if(agree == 'y')
		{
			cout << "trick: ";
			in >> _trick;
			in.ignore(100, '\n');
			_dog.tricks.push_back(_trick);
		}
	} while(agree == 'y');

	return in;
}

Dog::~Dog()
{}


//Cat has a field that tells the time it will take for this cat to adjust to its new home
Cat::Cat(): Animal(), energy(0)
{}


Cat::Cat(string _name, string _breed, int _care_level, int _temperament, list<string> _characteristics, int _mass, int _energy):
	Animal(_name, _breed, _care_level, _temperament, _characteristics, _mass), energy(_energy)
{}


string Cat::get_breed() const
{
	return Animal::get_breed();
}

string Cat::get_name() const
{
	return Animal::get_name();
}

void Cat::display() const
{
	cout << "Cat\n";
	Animal::display();

	cout << "energy level (1-10): " << energy << endl;
	cout << "________________\n\n";
}


bool Cat::is_cared() const
{
	return (care_level >= CAT_CARE);
}


bool Cat::is_friendly() const
{	
	return (temperament > CAT_TEMPERAMENT);
}


bool Cat::good_mass() const
{
	return (mass <= CAT_MASS);
}


//returns true when a random value is lower than energy
//the higher the energy, the more likely the cat is to be away!
bool Cat::is_away() const
{
	srand(time(NULL));
	return ((1 + rand() % 10) < energy);
}

istream & operator >> (istream & in, Cat & _cat)
{
	cout << "name: ";
	in >> _cat.name;
	in.ignore(100, '\n');
	cout << "breed: ";
	in >> _cat.breed;
	in.ignore(100, '\n');

	cout << "care level (1 - 10): ";
	in >> _cat.care_level;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("care level");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_cat.care_level > 10 || _cat.care_level < 1) throw (_cat.care_level);
	in.ignore(100, '\n');

	cout << "temperament (1 - 10): ";
	in >> _cat.temperament;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("temperament");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_cat.temperament > 10 || _cat.temperament < 1) throw (_cat.temperament);
	in.ignore(100, '\n');

	string _characteristic;
	char agree {'\0'};
	do
	{
		cout << "add a characterisic? (y / n): ";
		cin >> agree;
		cin.ignore(100, '\n');
		if(agree == 'y')
		{
			cout << "characteristic: ";
			in >> _characteristic;
			in.ignore(100, '\n');
			_cat.characteristics.push_back(_characteristic);
		}
	} while(agree == 'y');

	cout << "mass (must be at least 1kg): ";
	in >> _cat.mass;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("mass");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number that is at least 1 in this field\n");
		throw (err);
	}
	if (_cat.mass < 1) throw (_cat.mass);
	in.ignore(100, '\n');

	cout << "energy (1 - 10): ";
	in >> _cat.energy;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("energy");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}

	if (_cat.energy > 10 || _cat.energy < 1) throw (_cat.energy);
	return in;
}

Cat::~Cat()
{}

//Now the mosnter class. The monster class has a bool that records if the monster can fly or not
//The special funciton it has is a fun little animation of riding the monster somewhere (this is a void function)
//But for now it is simply a message based on if the monster has wings or not (may keep it like this so I can be 
//Done sooner
Monster::Monster(): Animal(), wings(false)
{}


Monster::Monster(string _name, string _breed, int _care_level, int _temperament, list<string> _characteristics, int _mass, bool _wings):
	Animal(_name, _breed, _care_level, _temperament, _characteristics, _mass), wings(_wings)
{}


string Monster::get_breed() const
{
	return Animal::get_breed();
}

string Monster::get_name() const
{
	return Animal::get_name();
}


void Monster::display() const
{
	cout << "Monster\n";
	Animal::display();
	cout << "mass: " << mass << endl;
	cout << (wings ? "this monster can fly!\n" : "this monster can't fly\n");
	cout << "________________\n\n";
}


bool Monster::is_cared() const
{
	return (care_level >= MONSTER_CARE);
}


bool Monster::is_friendly() const
{	
	return (temperament > MONSTER_TEMPERAMENT);
}


bool Monster::good_mass() const
{
	return (mass <= MONSTER_MASS);
}

//Since this method should only be used if the monster can fly, it would be an
//error to try to fly a monster that has no wings
void Monster::fly() const
{
	if(wings)
	{
		cout << flying;
		cout << "\nthis monster can fly!\n";
	}
	else 
	{
		cout << no_fly;
		cout << "\nthis monster cannot fly\n";
	}
}


istream & operator >> (istream & in, Monster & _monster)
{
	cout << "name: ";
	in >> _monster.name;
	in.ignore(100, '\n');
	cout << "breed: ";
	in >> _monster.breed;
	in.ignore(100, '\n');

	cout << "care level (1 - 10): ";
	in >> _monster.care_level;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("care level");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_monster.care_level > 10 || _monster.care_level < 1) throw (_monster.care_level);
	in.ignore(100, '\n');

	cout << "temperament (1 - 10): ";
	in >> _monster.temperament;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("temperament");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number 1 - 10 in this field\n");
		throw (err);
	}
	if (_monster.temperament > 10 || _monster.temperament < 1) throw _monster.temperament;
	in.ignore(100, '\n');

	string _characteristic;
	char agree {'\0'};
	do
	{
		cout << "add a characterisic? (y / n): ";
		cin >> agree;
		cin.ignore(100, '\n');
		if(agree == 'y')
		{
			cout << "characteristic: ";
			in >> _characteristic;
			in.ignore(100, '\n');
			_monster.characteristics.push_back(_characteristic);
		}
	} while(agree == 'y');

	cout << "mass (must be at least 1kg): ";
	in >> _monster.mass;
	if(in.fail())
	{
		non_int_err err;
		//err.set_location("mass");
		//in.clear();
		//in.ignore(100, '\n');
		//throw invalid_argument("expected a number that is at least 1 in this field\n");
		throw (err);
	}
	if (_monster.mass < 1) throw (_monster.mass);
	in.ignore(100, '\n');

	do
	{
		cout << "can this monster fly? (y / n): ";
		in >> agree;
		if(agree == 'y') _monster.wings = true;
		else if(agree == 'n') _monster.wings = false;
		if (agree != 'y' && agree != 'n')
		{
			cout << "enter either y or n\n";
			in.ignore(100, '\n');
		}
	}
	while (agree != 'y' && agree != 'n');

	return in;
}


Monster::~Monster()
{}
//end of core hierarchy functions
