#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>

#include "Game.h"
#include "State.h"
#include "Hajscore.h"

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
        states.push(new Hajscore{});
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

            active_state->update(clock.restart());
            window.clear();
            active_state->render(window);
            window.display();
            active_state->get_next_state(states);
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
    program prog {};
    prog.start();
    return 0;
}
