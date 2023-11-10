#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>

#include "Game.h"
#include "State.h"

using namespace std;

// Bör delas upp i flera filer iaf en som definerar program

unsigned const screenw {1280};
unsigned const screenh {720};


class program
{   
public:

    program() : prog_is_running{true},
                window{sf::VideoMode(screenw, screenh), "Hajar ibland oss"},
                states{},
                clock{}
    {
        states.push(new Game{}); // ska nog i senare implementationer in skapa ett Game
    }
    ~program()
    {
        while ( !states.empty() )
        {
            delete states.top();
            states.pop();
        }
    }

    // loopen som körs i spelet
    void start()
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
            states.top()->update(clock.restart());

            // display delen
            window.clear();
            states.top()->render(window);
            window.display();
        }
    }
private:
    bool prog_is_running;
    sf::RenderWindow window;
    stack<State*> states;
    sf::Clock clock;
};

int main()
{
    program prog_example {};
    prog_example.start();
    return 0;
}
