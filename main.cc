#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>

#include "Game.h"
#include "State.h"

using namespace std;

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
        states.push(new Game{});
    }
    ~program()
    {
        while ( !states.empty() )
        {
            delete states.top();
            states.pop();
        }
    }
    void start()
    {
        while ( prog_is_running )
        {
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

            states.top()->update(clock.restart());
            window.clear();
            states.top()->render();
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
