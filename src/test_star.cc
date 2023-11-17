#include "Game_Object.h"
#include "Star.h"
#include "Player.h"
#include "Projectile.h"
#include "Static.h"
#include "Dynamic.h"
#include "Mortal.h"

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
#include <stack>
#include <vector>

unsigned const screenw {640};
unsigned const screenh {640};



Player player1{50,69, "resources/images/shark.png"};
Star star1{320,320, "resources/images/star.png"};
Projectile projectile{0, 0, "resources/images/missile.png"};
std::vector<Projectile> projectiles;

class program
{   
public:
    sf::RenderWindow window;
    bool progIsRunning;

    program() : progIsRunning{true}, window{sf::VideoMode(screenw, screenh), "Exempel"}
    {

    }

    ~program() = default;

    

    
    


    void start()
    {   


        while ( progIsRunning )
        {
            sf::Event event;
            while (window.pollEvent(event))
            {
                if (event.type == sf::Event::Closed 
                    || event.key.code == sf::Keyboard::Escape)
                {
                    progIsRunning = false;
                    window.close();
                }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                {
                    projectile.set_position(player1.get_position());
                    projectile.set_rotation(player1.get_rotation());
                    projectiles.push_back(projectile);
                }
               

                if (player1.get_sprite().getGlobalBounds().intersects(star1.get_sprite().getGlobalBounds()))
                {
                    star1.collides();
                }
                
            }
            window.clear();
             // Update and draw all projectiles
            for (std::vector<Projectile>::iterator it = projectiles.begin(); it != projectiles.end();) {
                it->update();
                window.draw(it->get_sprite());

                // Remove projectiles that go off-screen
                if (it->get_position().x > window.getSize().x) {
                    it = projectiles.erase(it);
                } else {
                    ++it;
                }
            }

            player1.update();
            star1.update();
            window.draw(star1.get_sprite());
            window.draw(player1.get_sprite());
            window.display();
        }
    }
};

int main()
{
    program prog_example {};
    prog_example.start();
    return 0;
}

