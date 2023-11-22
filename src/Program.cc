#include <SFML/Graphics.hpp>
#include "Program.h"
#include "Main_Menu.h"
#include <string>

#include <iostream>

Program::Program(unsigned const screenw, unsigned const screenh) :
    prog_is_running{true},
    window{sf::VideoMode(screenw, screenh), "Hajar ibland oss"},
    states{},
    clock{},
    input_text_bool {false},
    input_text {""}
{
    states.push(new Main_Menu{});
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
        State* active_state = states.top();
        
        while ( window.pollEvent(event) )
        {
            if ( event.type == sf::Event::Closed )
            {
                prog_is_running = false;
                window.close();
            }
            active_state->handle(event);
        }

        // update delen
        active_state ->update(window, clock.restart());

        // display delen
        window.clear();
        active_state ->render(window);
        window.display();

        // delen som ger nästa state
        active_state ->get_next_state(states);
    }
}