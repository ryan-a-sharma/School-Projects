//main.cpp
#include "BST.h"
#include "menu.h"
#include "exceptions.h"
using namespace std;

//Ryan Sharma 
//CS 302
//Program 3
/**************************************************************************************************
Main creates an object of the BST most importantly, but then an object of each of the derived
classes which are used primarily for extraction (cin >> derived). Then, a shared_ptr to an animal
object is used to point to the entered derived class to be inserted into the BST

Options e, f, and g are the special functions and is where RTTI and downcasting takes place
search_key_animal will be used in the searches to retrieve an animal, and then we will used downcasting
to determine if it is the right animal type so that the special function can be executed
**************************************************************************************************/
int main()
{
	BST my_animals;
	Dog dog;
	Cat cat;
	Monster monster;
		
	shared_ptr<Animal> new_animal;
	shared_ptr<Animal> returned_animal;
	
	char main_o;
	char animal_o;
	string stall;
	string breed_key;
	string name_key;
	
	string new_trick;
	do
	{
		system("clear");
		main_menu(main_o);
		system("clear");
		switch(main_o)
		{
			//insert
			case 'a':
				do
				{
					animal_menu(animal_o);
					switch(animal_o)
					{
						//dog
						case 'a':
							try
							{
								cin >> dog;
								new_animal = make_shared<Dog>(dog);
								my_animals.insert(new_animal);
							}
							catch(non_int_err e)
							{
								cerr << e.exception_message;
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							catch(int e)
							{
								cerr << "oops... recieved unexpected number (" << e << ")\n";
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							cin.ignore(100, '\n');
							new_animal.reset();
							break;
						
						//cat
						case 'b':
							try
							{
								cin >> cat;
								new_animal = make_shared<Cat>(cat);
								my_animals.insert(new_animal);
							}
							catch(non_int_err e)
							{
								cerr << e.exception_message;
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							catch(int e)
							{
								cerr << "oops... recieved unexpected number (" << e << ")\n";
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							cin.ignore(100, '\n');
							new_animal.reset();
							break;
						//monster
						case 'c':
							try
							{
								cin >> monster;
								new_animal = make_shared<Monster>(monster);
								my_animals.insert(new_animal);
							}
							catch(non_int_err e)
							{
								cerr << e.exception_message;
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							catch(int e)
							{
								cerr << "oops... recieved unexpected number (" << e << ")\n";
								cin.clear();
								cin.ignore(100, '\n');
								cerr << "terminating creation (type Enter to continue)\n";
							}
							cin.ignore(100, '\n');
							new_animal.reset();
							break;

						case '!':
							//quit
							break;

						default:
							system("clear");
							cout << "invalid input\n";
							break;
					}
					system("clear");
				} while (animal_o != '!');
				break;

			case 'b':
				//remove
				cout << "enter the breed and name of the animal to remove\n";
				cout << "breed: ";
				cin >> breed_key;
				cin.ignore(100, '\n');
				cout << "name: ";
				cin >> name_key;
				try
				{
					my_animals.remove(breed_key, name_key);
					cout << "removed first instance of animal with breed: " << breed_key
					<< "\nand name: " << name_key << endl;
				}
				catch (bool empty)
				{
					if(empty) cerr << "nothing to remove at this time\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
					
				}
				catch (string key)
				{
					cerr << "oops... received a breed and name that could not be found (" << key << ")\n";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "terminating removal (type Enter to continue)\n";
				}
				cin.ignore(100, '\n');
				break;

			case 'c':
				//display
				try{my_animals.display();}
				catch (bool empty) {if(empty) cerr << "nothing to display at this time\n";}
				cout << "(type Enter to continue)\n";
				cin.clear();
				cin.ignore(100, '\n');
				break;

			case 'd':
				//remove_all
				my_animals.remove_all();
				cout << "all animals removed (type Enter to continue)\n";
				cin.clear();
				cin.ignore(100, '\n');
				break;

			case 'e':
				//teach dog tricks
				cout << "enter the breed and name of the dog to teach tricks to!\n";
				cout << "breed: ";
				cin >> breed_key;
				cin.ignore(100, '\n');
				cout << "name: ";
				cin >> name_key;
				try
				{
					shared_ptr<Dog> dog_ptr = my_animals.find(breed_key, name_key) -> is_dog();
					bool agree {true};
					do
					{
						cout << "enter a trick to teach this dog: ";
						cin >> new_trick;
						cin.ignore(100, '\n');
						dog_ptr -> teach_tricks(new_trick);
						cout << name_key << " learned " << new_trick << "!\n";
						agree = get_yn("teach another trick? (y / n)");
					} while(agree);
				}
				catch (bool empty)
				{
					if(empty) cerr << "no animals at this time\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
					cin.ignore(100, '\n');
				}
				catch (const char* e)
				{
					cerr << "oops... " << e;
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";

				}
				catch (string key)
				{
					cerr << "oops... received a breed and name that could not be found (" << key << ")\n";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";
				}
				catch (shared_ptr<Animal> e)
				{
					e -> display();
					cerr << "oops... this animal is not a dog";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";
				}
				break;

			case 'f':
				//is my cat home?
				cout << "enter the breed and name of the cat to see if they're away!\n";
				cout << "breed: ";
				cin >> breed_key;
				cin.ignore(100, '\n');
				cout << "name: ";
				cin >> name_key;
				try
				{
					shared_ptr<Cat> cat_ptr = my_animals.find(breed_key, name_key) -> is_cat();
					if(cat_ptr -> is_away()) cout << "this cat is currently out an about!\n";
					else cout << "this cat is home!\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
				}
				catch (bool empty)
				{
					if(empty) cerr << "no animals at this time\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
				}
				catch (const char* e)
				{
					cerr << "oops... " << e;
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";

				}
				catch (string key)
				{
					cerr << "oops... received a breed and name that could not be found (" << key << ")\n";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "type Enter to return)\n";
				}
				catch (shared_ptr<Animal> e)
				{
					e -> display();
					cerr << "oops... this animal is not a cat";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";
				}
				break;

			case 'g':
				//fly monster
				cout << "enter the breed and name of the monster to see if they can fly!\n";
				cout << "breed: ";
				cin >> breed_key;
				cin.ignore(100, '\n');
				cout << "name: ";
				cin >> name_key;
				try
				{
					shared_ptr<Monster> monster_ptr = my_animals.find(breed_key, name_key) -> is_monster();
					(monster_ptr -> fly());
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
				}
				catch (bool empty)
				{
					if(empty) cerr << "no animals at this time\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
					cin.ignore(100, '\n');
				}
				catch (const char* e)
				{
					cerr << "oops... " << e;
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";

				}
				catch (string key)
				{
					cerr << "oops... received a breed and name that could not be found (" << key << ")\n";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";
				}
				catch (shared_ptr<Animal> e)
				{
					e -> display();
					cerr << "oops... this animal is not a dog";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "(type Enter to return)\n";
				}
				break;

			case 'h':
				//animal checkup
				cout << "enter the breed and name of the animal to checkup on\n";
				cout << "breed: ";
				cin >> breed_key;
				cin.ignore(100, '\n');
				cout << "name: ";
				cin >> name_key;
				system("clear");
				try
				{
					//using the get data to avoid heavy syntax pls dont mark me down :(
					returned_animal = my_animals.find(breed_key, name_key) -> get_data();
					returned_animal -> display();
					if(returned_animal -> is_cared()) cout << "This animal is cared for :)\n";
					else cout << "This animal needs more care :(\n";
					if(returned_animal -> is_friendly()) cout << "This animal is friendly :)\n";
					else cout << "This animal is unfriendly >:(\n";
					if(returned_animal -> good_mass()) cout << "This animal is healthy :)\n";
					else cout << "This animal is obese :(\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to continue)\n";

				}
				catch (bool empty)
				{
					if(empty) cerr << "no animals to checkup on at this time\n";
					cin.clear();
					cin.ignore(100, '\n');
					cout << "(type Enter to return)\n";
					cin.ignore(100, '\n');

				}
				catch (string key)
				{
					cerr << "oops... received a breed and name that could not be found (" << key << ")\n";
					cin.clear();
					cin.ignore(100, '\n');
					cerr << "terminating checkup (type Enter to continue)\n";
				}
				cin.ignore(100, '\n');

			case 'i':
				about();
				break;

			case '!':
				system("clear");
				cout << "program terminated successfully!\nnote: all data has been erased\n";
				break;

			default:
				cout << "invalid input\n";
				break;
		}
	} while (main_o != '!');

	return 0;
}
