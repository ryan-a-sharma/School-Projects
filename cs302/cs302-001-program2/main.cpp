//main.cpp
#include <iostream>
#include <chrono>
#include <thread>
#include "Activity.h"
#include "DLL.h"
#include "menu.h"

using namespace std;

//g++ -std=c++17 *.cpp -g -Wall
//valgrind --leak-check=yes --track-origins=yes ./a.out

int main()
{
	DLL<Tour> tours;
	DLL<Game> games;
	DLL<Party> parties;

	Tour my_tour;
	Game my_game;
	Party my_party;

	char o {'\0'};
	char tour_o {'\0'};
	char game_o {'\0'};
	char party_o {'\0'};

	string key;
	
	Tour key_tour;
	Party key_party;

	string stall;

	do
	{
		main_menu(o);
		switch(o)
		{
			case 'a':
				system("clear");
				do
				{
					tour_menu(tour_o);
					switch(tour_o)
					{
						case 'a':
							system("clear");
							cout << "===== Add Tour Destination =====\n\n";
							cin >> my_tour;
							cin.ignore(100, '\n');
							tours += my_tour;
							system("clear");
							cout << "Added tour destination your itenerary\n\n";
							break;

						case 'b':
							system("clear");
							cout << "===== Take Tour =====\n";
							cout << "\nStarting the tour!\n\n";
							try{tours.step_display();}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << endl;
							}
							cout << "Returned home\n\n";
							break;

						case 'c':
							system("clear");
							cout << "===== Tour itenerary =====\n";
							try{cout << tours;}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << " add a tour destination first!\n";
							}
							get_string("\n\n\ntype anything + Enter to continue\n", stall); 
							system("clear");
							break;
						
						case 'd':
							system("clear");
							cout << "===== Cancel Tour =====\n\n";
							cout << "Enter the tour destination to cancel: ";
							cin >> key;
							cin.ignore(100, '\n');
							system("clear");
							try
							{
								key_tour.set_location(key);
								tours -= key_tour;
								cout << "Removed a tour at:\n" << key << endl;
							}
							catch(const char *e)
							{
								cerr << "Oops... " << e << "tour at:\n" 
								     << key << endl << endl;
							}
							break;
						
						case 'e':
							system("clear");
							tours.clear();
							cout << "itenerary cleared.\n\n";
							break;


						case '!':
							system("clear");
							break;

						default:
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}
				} while (tour_o != '!');
				break;

			case 'b':
				system("clear");
				do
				{
					game_menu(game_o);
					switch(game_o)
					{	
						case 'a':
							system("clear");
							cout << "===== New Game =====\n";
							cin >> my_game;
							games += my_game;
							system("clear");
							my_game.play();
							break;
							
						case 'b':
							system("clear");
							cout << "===== Display Game History =====\n";
							try{games.step_display();}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << endl;
							}
							cout << endl;
							break;

						case 'c':
							system("clear");
							cout << "===== Dispay All Game History =====\n";
							try{cout << games;}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << " play a game first!\n";
							}
							get_string("\n\n\ntype anything + Enter to continue\n", stall); 
							system("clear");
							break;

						case 'd':
							system("clear");
							cout << "===== Clear History =====\n";
							games.clear();
							break;
				
						case '!':
							system("clear");
							break;

						default:
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}
				} while (game_o != '!');
				break;

			case 'c':
				system("clear");
				do
				{
					party_menu(party_o);
					switch(party_o)
					{
						case 'a':
							system("clear");
							cout << "===== Add Party =====\n";
							cin >> my_party;
							cin.ignore(100, '\n');
							parties	+= my_party;
							system("clear");
							cout << "Addded Party to agenda\n\n";
							break;
							
						case 'b':
							system("clear");
							cout << "===== Party! =====\n";
							cout << "\nStarting the Party!\n\n";
							try{tours.step_display();}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << endl;
							}
							cout << "Party is over\n\n";
							break;

						case 'c':
							system("clear");
							cout << "===== Party Agenda =====\n";
							try{cout << parties;}
							catch(const char *e)
							{
								system("clear");
								cerr << "Oops... " << e << " add a party first!\n";
							}
							get_string("\n\n\ntype anything + Enter to continue\n", stall); 
							system("clear");
							break;
						
						case 'd':
							system("clear");
							cout << "===== Cancel Party =====\n";
							cout << "Enter the Event of the Party to cancel: ";
							cin >> key;
							cin.ignore(100, '\n');
							system("clear");
							try
							{
								key_party.set_event(key);
								parties -= key_party;
								cout << "Removed a party with event matching:\n" << key << endl;
							}

							catch(const char *e)
							{
								cerr << "Oops... " << e << "party with event:\n" 
								     << key << endl << endl;
							}
							break;
						
						case 'e':
							system("clear");
							parties.clear();
							cout << "canceled all parties\n\n";
							break;

						case '!':
							system("clear");
							break;
							
						default:
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}
				} while (party_o != '!');
				break;
			
			case 'i':
				system("clear");
				info();
				break;			

			case '!':
				system("clear");
				cout << "program terminated successfully!\nnote: all data has been erased\n";
				break;

			default:
				system("clear");
				cout << "invalid entry. try again\n\n";
				break;
		}

	} while (o != '!');	



	return 0;
}
