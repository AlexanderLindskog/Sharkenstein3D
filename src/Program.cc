#include <SFML/Graphics.hpp>
#include "Program.h"
#include "Main_Menu.h"
#include <string>
#include <iostream>
#include <typeinfo>
#include <SFML/Audio.hpp>
#include "Game.h"
#include <unordered_map>
#include <stack>

Program::Program(unsigned const screenw, unsigned const screenh) :
    prog_is_running{true},
    window{sf::VideoMode(screenw, screenh), "Hajar ibland oss"},
    states{},
    clock{}
{
    sf::Vector2i origin {0, 0};
    window.setPosition(origin);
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
    std::unordered_map<std::string, std::string> stateMusicMap = {
        {"Game", "atdoomsgate.ogg"},
        {"Main_Menu", "menu_music.ogg"},
        {"Hajscore", "offspring.ogg"}
        
    };

    sf::Music music;
    music.openFromFile("resources/menu_music.ogg");
    music.setVolume(70.f);
    music.play();
    music.setLoop(true);
    bool change_state {false};
    std::string state_now = "Main_Menu";
    std::stack<State*> state_now_stack;
    state_now_stack.push(states.top());


    

    while (prog_is_running)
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

        

        if (typeid(*state_now_stack.top()) != typeid(*active_state))
        {
            state_now_stack.pop();
            state_now_stack.push(active_state);
            auto typeName = typeid(*active_state).name();
            std::string typeStr(typeName);
            typeStr.erase(0, 1);
            music.stop();
            state_now = typeStr;
            std::cout << "Changing state to: " << state_now << std::endl;
            auto it = stateMusicMap.find(state_now);
            if (it != stateMusicMap.end())
            {
                if (!music.openFromFile("resources/" + it->second))
                {
                    std::cout << "Failed to load music for state: " << it->first << std::endl;
                }
                else
                {
                    music.setVolume(70.f);
                    music.play();
                    music.setLoop(true);
                }
            }
            
        }

        
        // display delen
        window.clear();
        active_state ->render(window);
        window.display();

        // delen som ger nästa state
        active_state ->get_next_state(states);
    }
}


