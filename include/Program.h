#if !defined(PROGRAM)
#define PROGRAM

#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include <string>

#include "State.h"

class Program
{
public:
    Program(unsigned const, unsigned const);
    ~Program();
    void start();
    //void change_music(State* active_state);

private:
    bool prog_is_running;
    sf::RenderWindow window;
    std::stack<State*> states;
    sf::Clock clock;
    //sf::Music music;
};

#endif // PROGRAM