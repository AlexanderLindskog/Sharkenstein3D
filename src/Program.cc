#include <SFML/Graphics.hpp>
#include "Program.h"
#include "Game.h"

Program::Program(unsigned const screenw, unsigned const screenh) :
    prog_is_running{true},
    window{sf::VideoMode(screenw, screenh), "Hajar ibland oss"},
    states{},
    clock{}
{
    states.push(new Game{}); // ska nog i senare implementationer in skapa ett Game
}

Program::~Program()
{
    while ( !states.empty() )
    {
        delete states.top();
        states.pop();
    }
}

void Program::start()
{
    while ( prog_is_running )
    {
        // handle delen
        sf::Event event {};
        
        while ( window.pollEvent(event) )
        {
            if ( event.type == sf::Event::Closed )
            {
                prog_is_running = false;
                window.close();
            }
            states.top()->handle(event);
        }

        // update delen
        states.top()->update(window, clock.restart());

        // display delen
        window.clear();
        states.top()->render(window);
        window.display();
    }
}