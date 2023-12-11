#include <SFML/Graphics.hpp>
#include <SFML/Window/VideoMode.hpp>
#include "Program.h"
#include "Main_Menu.h"
#include <string>
#include <iostream>
#include <SFML/Audio.hpp>
#include "Game.h"
#include <unordered_map>
#include <stack>
#include <memory>

Program::Program(unsigned const screenw, unsigned const screenh) :
    prog_is_running{true}, 
    window{sf::VideoMode(sf::VideoMode::getDesktopMode().width, sf::VideoMode::getDesktopMode().height), "Hajar ibland oss", sf::Style::Fullscreen},
    states{},
    clock{},
    music{}
{
    sf::Vector2i origin {0, 0};
    window.setPosition(origin);
    states.push(std::make_shared<Main_Menu>());
    states.top()->play_music(music);
}

void Program::start()
{
    std::shared_ptr<State> active_state = states.top();
    while (prog_is_running)
    {
        // musik delen
        if (states.top() != active_state)
        {
            music.stop();
            states.top()->play_music(music);
        }

        // updatera aktiv state
        active_state = states.top();

        // handle delen
        sf::Event event {};
        while ( window.pollEvent(event) )
        {
            if ( event.type == sf::Event::Closed )
            {
                prog_is_running = false;
                window.close();
            }
            active_state->handle(event);
        }

        //sf::View view {{sf::Vector2f(1280/2, 720/2), sf::Vector2f(1280, 720)}};
        //window.setView(view);

        // update delen
        active_state->update(window, clock.restart());

        // display delen
        window.clear();

        active_state->render(window);

        window.display();
        
        // delen som ger nästa state
        active_state->get_next_state(states);
    }
}
