#include "Game_Object.h"
#include "Star.h"
#include "Player.h"
#include "Projectile.h"
#include "Static.h"
#include "Dynamic.h"
#include "Mortal.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
#include <stack>

unsigned const screenw {640};
unsigned const screenh {640};



Player player1{50,69, "resources/images/shark.png"};
Star star1{320,320, "resources/images/star.png"};
Projectile projectile{0, 0, "resources/images/missile.png"};
std::stack<Projectile> projectile_stack;








/*
int main()
{
    // create the window
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");

    // run the program as long as the window is open
    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        sf::Event event;
        while (window.pollEvent(event))
        {
            // "close requested" event: we close the window
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // clear the window with black color
        window.clear(sf::Color::Black);

        // draw everything here...
        // window.draw(...);
        window.draw(star1.sprite);
        // end the current frame
        window.display();
    }

    return 0;
}
*/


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
                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::W)
                    {
                        player1.process_event(sf::Keyboard::W, true);
                    }
                    if (event.key.code == sf::Keyboard::S)
                    {
                        player1.process_event(sf::Keyboard::S, true);
                    }
                    if (event.key.code == sf::Keyboard::A)
                    {
                        player1.process_event(sf::Keyboard::A, true);
                    }
                    if (event.key.code == sf::Keyboard::D)
                    {
                        player1.process_event(sf::Keyboard::D, true);
                    }
                    if (event.key.code == sf::Keyboard::Space)
                    {
                        projectile.set_position(player1.get_position());
                        projectile_stack.push(projectile);
                    }
                }
                if (player1.get_sprite().getGlobalBounds().intersects(star1.get_sprite().getGlobalBounds()))
                {
                    star1.collides();
                }
            }
            window.clear();
            if(!projectile_stack.empty())
            {   
                projectile_stack.top().update();
                window.draw(projectile_stack.top().get_sprite());
                if (projectile_stack.top().get_position().x > 640)
                {
                    projectile_stack.pop();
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

