//main.cpp
#include "Celebrity.h"
#include "Actor.h"
#include "Artist.h"
#include "ccreator.h"
#include "menu.h"


int main()
{
	char opt  {'\0'};
	char actor_opt {'\0'};	
	char movie_opt  {'\0'};
	char artist_opt  {'\0'};
	char ccreator_opt  {'\0'};

	int result {0};

	string stall;

	string name;

	string time;
	int index {0};
	int range {0};

	string title;
	bool autograph {false};

	string charac;
	float raffle_cost {0.00};
	bool raffle {false};
	
	string merch;
	float merch_cost {0.00};
	bool member {false};	
	float mmbr_dsc {0.00};

	string key;
	
	ActorArray my_actors;
	ArtistVector my_artists;
	ccreatorCLL my_ccreators;
	
	do
	{
		main_menu(opt);
		switch(opt)
		{
			case 'a':
				system("clear");
				do
				{
					actor_menu(actor_opt);	
					switch(actor_opt)
					{
						case 'a':
							system("clear");
							cout << "==========\nnew actor\n==========\n\n";
							get_string("enter the actor's name: ", name);	
							get_string("enter a time to meet with this actor: ", time);
							system("clear");
							cout << "actor " << name << " made\n\n"; 
							my_actors.mk_actor(name, time);
							break;

						case 'b':
							system("clear");
							cout << "==========\ndisplay an actor\n==========\n\n";
							get_string("enter the actor's name: ", key);
							result = my_actors.display_actor(key);
							system("clear");

							if(result)
							{
								cout << "found " << result << " actors matching name '" << key << "'\n----------\n\n\n";
								my_actors.display_actor(key);
							}
							else
								cout << "could not find actor '" << key << "'\n\n";
							
							get_string("\n\n\n(type anything + Enter to continue)\n", stall); 
							stall.clear();

							system("clear");
							break;

						case 'c':
							system("clear");
							cout << "==========\ndisplay all actors\n==========\n\n";
							result = my_actors.display_all();
							
							if(!result)
								cout << "no actors to display at this time\n";

							get_string("\n\n\n(type anything + Enter to continue)\n", stall);
							stall.clear();
							
							system("clear");
							break;

						case 'd':	
							system("clear");
							cout << "==========\nremove an actor\n==========\n\n";
							get_string("enter the actor's name: ", key);
							result = my_actors.rm_actor(key);
							//system("clear");

							if(result)	
								cout << "removed " << result << " actors matching name '" << key << "'\n\n";
							else
								cout << "could not find actor '" << key << "'\n\n";
							break;

						case 'e':
							system("clear");
							cout << "==========\nremove all actors\n==========\n\n";
							result = my_actors.rm_all();
							cout << "removed " << result << " actors\n";
							break;


						case 'f':
							do
							{
								system("clear");
								range = my_actors.display_all();
								if(!range)
									cout << "enter some actors first!\n\n";
							
								else
								{
									get_string("enter the name of the actor to edit movies for: ", key);
									index = my_actors.find_actor(key);
								}

							} while(range == 0 || index == 0);

							--index;

							do
							{
								movie_menu(movie_opt);
								switch(movie_opt)
								{
									case 'a':
										system("clear");
										cout << "==========\nnew movie\n==========\n\n";
										get_string("enter the movie's title: ", title);	
										autograph = get_yn("get an autograph from actor for this movie?");
										system("clear");
										cout << "movie " << title << " made\n\n"; 
										my_actors.actor_mk_movie(index, title, autograph);
										break;

									case 'b':
										system("clear");
										cout << "==========\ndisplay a movie\n==========\n\n";
										get_string("enter the movie's title: ", key);
										result = my_actors.actor_display_movie(index, key);
										system("clear");

										if(result)
										{
											cout << "found " << result << " movies matching title '" << key << "'\n----------\n\n\n";
											my_actors.actor_display_movie(index, key);
										}
										else
											cout << "could not find movie '" << key << "'\n\n";

										get_string("\n\n\n(type anything + Enter to continue)\n", stall); 
										stall.clear();

										system("clear");
										break;

									case 'c':
										system("clear");
										cout << "==========\ndisplay all movies\n==========\n\n";
										result = my_actors.actor_display_all(index);

										if(!result)
											cout << "no movies to display at this time\n";

										get_string("\n\n\n(type anything + Enter to continue)\n", stall);
										stall.clear();

										system("clear");
										break;

									case 'd':	
										system("clear");
										cout << "==========\nremove a movie\n==========\n\n";
										get_string("enter the movie's title: ", key);
										result = my_actors.actor_rm_movie(index, key);
										system("clear");

										if(result)	
											cout << "removed " << result << " movies matching title '" << key << "'\n\n";
										else
											cout << "could not find movie '" << key << "'\n\n";
										break;

									case 'e':
										system("clear");
										cout << "==========\nremove all movies\n==========\n\n";
										result = my_actors.actor_rm_all(index);
										cout << "removed " << result << " movies\n";
										break;

									case '!':
										system("clear");
										break;
									default:	
										system("clear");
										cout << "invalid entry. try again\n\n";
										break;
								}

							} while (movie_opt != '!');
							break;
							
						case '!':
							system("clear");
							break;
						default:	
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}

				} while(actor_opt != '!');

				break;

			case 'b':
				system("clear");
				do
				{
					artist_menu(artist_opt);
					switch(artist_opt)
					{
						case 'a':
							system("clear");
							cout << "==========\nnew artist\n==========\n\n";
							get_string("enter the artist's name: ", name);	
							get_string("enter a character this artist is doing a raffle for: ", charac);
							get_float("enter the cost for a raffle ticket: $", raffle_cost);
							raffle = get_yn("enter in this artist's raffle? ");

							system("clear");
							cout << "artist " << name << " made\n\n";
							my_artists.mk_artist(name, charac, raffle_cost, raffle);
							break;

						case 'b':
							system("clear");
							cout << "==========\ndisplay an artist\n==========\n\n";
							get_string("enter the artist's name: ", key);
							result = my_artists.display_artist(key);
							system("clear");

							if(result)
							{
								cout << "found " << result << " artists matching name '" << key << "'\n----------\n\n\n";
								my_artists.display_artist(key);
							}
							else
								cout << "could not find artist '" << key << "'\n\n";

							get_string("\n\n\n(type anything + Enter to continue)\n", stall); 
							stall.clear();

							system("clear");

							break;

						case 'c':
							system("clear");
							cout << "==========\ndisplay all artists\n==========\n\n";
							result = my_artists.display_all();

							if(!result)
								cout << "no artists to display at this time\n";

							get_string("\n\n\n(type anything + Enter to continue)\n", stall);
							stall.clear();

							system("clear");
							break;

						case 'd':
							system("clear");
							cout << "==========\nremove an artist\n==========\n\n";
							get_string("enter the artist's name: ", key);
							result = my_artists.rm_artist(key);
							//system("clear");

							if(result)	
								cout << "removed " << result << " artists matching name '" << key << "'\n\n";
							else
								cout << "could not find artist '" << key << "'\n\n";

							break;

						case 'e':
							system("clear");
							cout << "==========\nremove all artists\n==========\n\n";
							result = my_artists.rm_all();
							cout << "removed " << result << " artists\n";
							break;

						case '!':
							system("clear");
							break;

						default:	
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}

				} while(artist_opt != '!');
				break;

			case 'c':
				system("clear");
				do
				{
					ccreator_menu(ccreator_opt);
					switch(ccreator_opt)
					{
						case 'a':
							system("clear");
							cout << "==========\nnew content creator\n==========\n\n";
							get_string("enter the content creator's name: ", name);	
							get_string("enter a description of the merch this content creator is selling: ", merch);
							get_float("enter the price of this item: $", merch_cost);
							member = get_yn("are you a member? ");
							get_float("enter member percent discount: ", mmbr_dsc);
							mmbr_dsc = (PERCENT - mmbr_dsc)/ PERCENT;

							system("clear");
							cout << "content creator " << name << " made\n\n"; 
							my_ccreators.mk_ccreator(name, merch, merch_cost, member, mmbr_dsc);
							break;

						case 'b':
							system("clear");
							cout << "==========\ndisplay a content creator\n==========\n\n";
							get_string("enter the content creator's name: ", key);
							result = my_ccreators.display_ccreator(key);
							system("clear");

							if(result)
							{
								cout << "found " << result << " content creators matching name '" << key << "'\n----------\n\n\n";
								my_ccreators.display_ccreator(key);
							}
							else
								cout << "could not find content creator '" << key << "'\n\n";

							get_string("\n\n\n(type anything + Enter to continue)\n", stall); 
							stall.clear();

							system("clear");
							break;

						case 'c':
							system("clear");
							cout << "==========\ndisplay all content creators\n==========\n\n";
							result = my_ccreators.display_all();

							if(!result)
								cout << "no content creators to display at this time\n";

							get_string("\n\n\n(type anything + Enter to continue)\n", stall);
							stall.clear();

							system("clear");
							break;

						case 'd':	
							system("clear");
							cout << "==========\nremove a content reator\n==========\n\n";
							get_string("enter the content creator's name: ", key);
							result = my_ccreators.rm_ccreator(key);
							//system("clear");

							if(result)	
								cout << "removed " << result << " content creators matching name '" << key << "'\n\n";
							else
								cout << "could not find content creator '" << key << "'\n\n";
							break;

						case 'e':
							system("clear");
							cout << "==========\nremove all content creators\n==========\n\n";
							result = my_ccreators.rm_all();
							cout << "removed " << result << " content creators\n";
							break;

						case '!':
							system("clear");
							break;
						default:	
							system("clear");
							cout << "invalid entry. try again\n\n";
							break;
					}

				} while(ccreator_opt != '!');
				break;

			case 'i':
				system("clear");
				about();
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

	} while(opt != '!');

	return 0;
}
