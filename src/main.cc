#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include "Game.h"
#include "State.h"
#include "Program.h"




unsigned const screenw {1280};
unsigned const screenh {720};

int main()
{   
    Program prog_example {screenw,screenh};
    prog_example.start();
    return 0;
}
