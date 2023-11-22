#if !defined(PROGRAM)
#define PROGRAM

#include <vector>
#include <SFML/Graphics.hpp>

#include <SFML/Graphics.hpp>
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

protected:
    bool input_text_bool;
    std::string input_text;
private:
    bool prog_is_running;
    sf::RenderWindow window;
    std::stack<State*> states;
    sf::Clock clock;
};

#endif // PROGRAM