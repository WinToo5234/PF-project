#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;

int screen_x = 1136;
int screen_y = 896;

// void movement()

void display_level(RenderWindow &window, char **lvl, Texture &bgTex, Sprite &bgSprite, Texture &blockTexture, Sprite &blockSprite, const int height, const int width, const int cell_size)
{
	window.draw(bgSprite);

	for (int i = 0; i < height; i += 1)
	{
		for (int j = 0; j < width; j += 1)
		{

			if (lvl[i][j] == '#')
			{
				blockSprite.setPosition(j * cell_size, i * cell_size);
				window.draw(blockSprite);
			}
		}
	}
}

void player_gravity(char **lvl, float &offset_y, float &velocityY, bool &onGround, const float &gravity, float &terminal_Velocity, float &player_x, float &player_y, const int cell_size, int &Pheight, int &Pwidth)
{
	offset_y = player_y;

	offset_y += velocityY;

	char bottom_left_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x) / cell_size];
	char bottom_right_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x + Pwidth) / cell_size];
	char bottom_mid_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x + Pwidth / 2) / cell_size];

	if (bottom_left_down == '#' || bottom_mid_down == '#' || bottom_right_down == '#')
	{
		onGround = true;
	}
	else
	{
		player_y = offset_y;
		onGround = false;
	}

	if (!onGround)
	{
		velocityY += gravity;
		if (velocityY >= terminal_Velocity)
			velocityY = terminal_Velocity;
	}

	else
	{
		velocityY = 0;
	}
}

int main()
{

	RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom", Style::Resize);
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(60);

	// level specifics
	const int cell_size = 64;
	const int height = 14;
	const int width = 18;
	char **lvl;

	// level and background textures and sprites
	Texture bgTex;
	Sprite bgSprite;
	Texture blockTexture;
	Sprite blockSprite;

	bgTex.loadFromFile("Data/bg_level1.png");
	bgSprite.setTexture(bgTex);
	bgSprite.setScale(static_cast<float>(screen_x)/bgTex.getSize().x,static_cast<float>(screen_y)/bgTex.getSize().y);
	bgSprite.setPosition(0, 0);

	blockTexture.loadFromFile("Data/block.png");
	blockSprite.setTexture(blockTexture);

	// Music initialisation
	Music lvlMusic;

	lvlMusic.openFromFile("Data/mus.ogg");
	lvlMusic.setVolume(20);
	lvlMusic.play();
	lvlMusic.setLoop(true);

	// player data
	float player_x = 0; // x position of player
	float player_y = 0; // y position of player

	const float gravity = 1; // gravity value for player

	Texture PlayerTexture;
	Sprite PlayerSprite;

	bool onGround = false;

	float offset_y = 0;
	float velocityY = 0;

	float terminal_Velocity = 20;
	const float horizontalSpeed = 200.f;
	Clock movementClock;
	Clock animationClock;
	const float animationFrameDuration = 0.15f;

	int PlayerHeight = 96;
	int PlayerWidth = 64;
	
	int StandingHeight=96;
	
	int CrouchHeight=70;
	bool isCrouching=false;
	
	bool facingLeft=false;

	PlayerTexture.loadFromFile("Data/playerstanding.png");
	PlayerSprite.setTexture(PlayerTexture);
	PlayerSprite.setScale(3.f, 3.f);
	PlayerSprite.setPosition(player_x, player_y);
	
	//Crawler's Data
	Texture CrawlerTexture;
	Sprite CrawlerSprite;
	
	float Crawler_x=600;
	int Crawler_height=52;
	float Crawler_y=13*cell_size-Crawler_height;
	float Crawler_speed=3;
	
	CrawlerTexture.loadFromFile("Data/spiked_crawler.png");
	CrawlerSprite.setTexture(CrawlerTexture);
	CrawlerSprite.setScale(0.2,0.2);
	CrawlerSprite.setPosition(Crawler_x, Crawler_y);
	
	//Blue Jumping Data
	Texture BlueJumpingTexture;
	Sprite BlueJumpingSprite;
	
	float BlueJumping_x=750;
	int BlueJumping_height=100;
	float BlueJumping_y=13*cell_size-BlueJumping_height;
	float BlueJumping_speed=3;
	float BlueJumping_velocityY=0;

        BlueJumpingTexture.loadFromFile("Data/blue_jumping_right.png");
	BlueJumpingSprite.setTexture(BlueJumpingTexture);
	BlueJumpingSprite.setScale(0.3,0.3);
	BlueJumpingSprite.setPosition(BlueJumping_x, BlueJumping_y);

        //Flying Insect Data
        Texture FlyingTexture;
        Sprite FlyingSprite;
        
        float Flying_x=800;
        float Flying_speed=4;
        float Flying_y=400;
        
        FlyingTexture.loadFromFile("Data/flying_insect_left.png");
	FlyingSprite.setTexture(FlyingTexture);
	FlyingSprite.setScale(0.3,0.3);
	FlyingSprite.setPosition(Flying_x, Flying_y);

	// creating level array
	lvl = new char *[height];
	for (int i = 0; i < height; i += 1)
	{
		lvl[i] = new char[width];
	}
        for (int i=0;i<height;i++){
	        for (int j=0; j<width;j++){
		        lvl[i][j]=' ';
		}
	}
	for(int i=8; i<width; i++){
	        lvl[12][i]='#';
	}
	for (int j = 0; j < 8; j += 1)
	{
		lvl[13][j] = '#';
	}
		int frame = 0;

	Event ev;
	// main loop
	while (window.isOpen())
	{

		while (window.pollEvent(ev))
		{
			if (ev.type == Event::Closed)
			{
				window.close();
			}

			if (ev.type == Event::KeyPressed)
			{
				if (ev.key.code == Keyboard::Up || ev.key.code == Keyboard::W)
				{
					if (onGround)
					{
						velocityY=-20;
						onGround=false;
					}
				}
			}
		}
		//Crawler Movement
		Crawler_x+=Crawler_speed;
                float Crawler_width=20;
                if(Crawler_x<0 || Crawler_x+Crawler_width>screen_x){
                        CrawlerTexture.loadFromFile("Data/spiked_crawler_left.png");
                        Crawler_speed=-Crawler_speed;
                }
                if(Crawler_x>player_x){
                        CrawlerTexture.loadFromFile("Data/spiked_crawler_left.png");
	                Crawler_speed=-3;
                }
                else if(Crawler_x<player_x){
                        CrawlerTexture.loadFromFile("Data/spiked_crawler.png");
	                Crawler_speed=3;
                }
                //Blue Jumping Movement
                if(BlueJumping_x<player_x){
                        BlueJumpingTexture.loadFromFile("Data/blue_jumping_right.png");
                        BlueJumping_x+=BlueJumping_speed;
                }
                else if(BlueJumping_x>player_x){
                        BlueJumpingTexture.loadFromFile("Data/blue_jumping_left.png");
                        BlueJumping_x-=BlueJumping_speed;
                }
                BlueJumping_velocityY+=gravity;
                BlueJumping_y+=BlueJumping_velocityY;
                float BlueJumpingFloorY=13*cell_size-BlueJumping_height;
                if (BlueJumping_y>=BlueJumpingFloorY){
                        BlueJumping_y=BlueJumpingFloorY;
                        BlueJumping_velocityY=-15;
                }
                //Flying Insect Movement
                if(Flying_x<player_x){
                        FlyingTexture.loadFromFile("Data/flying_insect_right.png");
                        Flying_x+=Flying_speed;
                }
                else if(Flying_x>player_x){
                        FlyingTexture.loadFromFile("Data/flying_insect_left.png");
                        Flying_x-=Flying_speed;
                }
                if(Flying_y<player_y)
                        Flying_y+=Flying_speed;
                else if(Flying_y>player_y)
                        Flying_y-=Flying_speed;
                //Player Movement
		float deltaTime = movementClock.restart().asSeconds();
		if (deltaTime > 0.05f)
			deltaTime = 0.05f;
		if((Keyboard::isKeyPressed(Keyboard::C) && onGround) && !isCrouching){
		        isCrouching=true;
		        PlayerHeight=StandingHeight;
		        player_y+=StandingHeight-CrouchHeight;
		}
		else if(!(Keyboard::isKeyPressed(Keyboard::C) && onGround) && isCrouching){
	                isCrouching=false;
		        PlayerHeight=StandingHeight;
		        player_y-=StandingHeight-CrouchHeight;
	        }
	        if(isCrouching){
                                if(Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A)){
			            player_x-=5;
			            facingLeft=true;
			            if (animationClock.getElapsedTime().asSeconds() >= animationFrameDuration){
				              if (frame==0)
					              PlayerTexture.loadFromFile("Data/playerCrouchingLeft1.png");
				              else if (frame==1)
					              PlayerTexture.loadFromFile("Data/playerCrouchingLeft2.png");
				              else if (frame==2)
					              PlayerTexture.loadFromFile("Data/playerCrouchingLeft3.png");
				              else
					              PlayerTexture.loadFromFile("Data/playerCrouchingLeft4.png");
			                      player_x+=horizontalSpeed*deltaTime;
				              PlayerSprite.setTexture(PlayerTexture, true);
				              frame=(frame+1)%4;
				              animationClock.restart();
			            }
			        }
			        else if(Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D)){
			            player_x+=5;
			            facingLeft=false;
			            if (animationClock.getElapsedTime().asSeconds() >= animationFrameDuration){
				              if (frame==0)
					              PlayerTexture.loadFromFile("Data/playerCrouchingRight1.png");
				              else if (frame==1)
					              PlayerTexture.loadFromFile("Data/playerCrouchingRight2.png");
				              else if (frame==2)
					              PlayerTexture.loadFromFile("Data/playerCrouchingRight3.png");
				              else
					              PlayerTexture.loadFromFile("Data/playerCrouchingRight4.png");
			                      player_x+=horizontalSpeed*deltaTime;
				              PlayerSprite.setTexture(PlayerTexture, true);
				              frame=(frame+1)%4;
				              animationClock.restart();
			            }
			        }
			        else{
			            PlayerTexture.loadFromFile("Data/playerCrouchingRight.png");
                                    PlayerSprite.setTexture(PlayerTexture, true);
			        }
                }
		else if(Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A)){
			player_x-=10;
			facingLeft=true;
			if (animationClock.getElapsedTime().asSeconds() >= animationFrameDuration){
				if (frame==0)
					PlayerTexture.loadFromFile("Data/playerRunningLeft1.png");
				else if (frame==1)
					PlayerTexture.loadFromFile("Data/playerRunningLeft2.png");
				else if (frame==2)
					PlayerTexture.loadFromFile("Data/playerRunningLeft3.png");
				else
					PlayerTexture.loadFromFile("Data/playerRunningLeft4.png");
			        player_x+=horizontalSpeed*deltaTime;

				PlayerSprite.setTexture(PlayerTexture, true);
				frame=(frame+1)%4;
				animationClock.restart();
			}
		}	
		else if(Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D)){
			player_x+=10;
			facingLeft=false;
			if (animationClock.getElapsedTime().asSeconds() >= animationFrameDuration){
				if (frame==0)
					PlayerTexture.loadFromFile("Data/playerRunningRight1.png");
				else if (frame==1)
					PlayerTexture.loadFromFile("Data/playerRunningRight2.png");
				else if (frame==2)
					PlayerTexture.loadFromFile("Data/playerRunningRight3.png");
				else
					PlayerTexture.loadFromFile("Data/playerRunningRight4.png");
			       player_x+=horizontalSpeed*deltaTime;

				PlayerSprite.setTexture(PlayerTexture, true);
				frame=(frame+1)%4;
				animationClock.restart();
			}
		}
		else if(Keyboard::isKeyPressed(Keyboard::F)){
		        if(facingLeft==false){
		                if (animationClock.getElapsedTime().asSeconds() >= animationFrameDuration){
				        if (frame==0)
				        	PlayerTexture.loadFromFile("Data/playerWhipRight1.png");
				        else if (frame==1)
					        PlayerTexture.loadFromFile("Data/playerWhipRight2.png");
				        else if (frame==2)
					        PlayerTexture.loadFromFile("Data/playerWhipRight3.png");
				        else
					        PlayerTexture.loadFromFile("Data/playerWhipRight4.png");
			                //player_x+=horizontalSpeed*deltaTime;

				        PlayerSprite.setTexture(PlayerTexture, true);
				        frame=(frame+1)%4;
				        animationClock.restart();
				}
			}
		}
		else{
		        if(facingLeft==true){
		                PlayerTexture.loadFromFile("Data/playerstandingleft.png");
			        PlayerSprite.setTexture(PlayerTexture, true);
			        animationClock.restart();
			        window.clear();
		        }
		        else{
		                PlayerTexture.loadFromFile("Data/playerstanding.png");
			        PlayerSprite.setTexture(PlayerTexture, true);
			        animationClock.restart();
			        window.clear();
		        }
		}
		if(player_x<0)
		    player_x=0;
		if ((player_x+PlayerWidth)>screen_x)
                    player_x=screen_x-PlayerWidth;
		// presing escape to close
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		window.clear();

		display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, height, width, cell_size);
		player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth);
		PlayerSprite.setPosition(player_x, player_y);
		window.draw(PlayerSprite);
		CrawlerSprite.setPosition(Crawler_x, Crawler_y);
		window.draw(CrawlerSprite);
		BlueJumpingSprite.setPosition(BlueJumping_x, BlueJumping_y);
		window.draw(BlueJumpingSprite);
		FlyingSprite.setPosition(Flying_x, Flying_y);
		window.draw(FlyingSprite);

		window.display();
	}

	// stopping music and deleting level array
	lvlMusic.stop();
	for (int i = 0; i < height; i++)
	{
		delete[] lvl[i];
	}
	delete[] lvl;

	return 0;
}
