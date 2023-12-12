#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include "Game.h"
#include "State.h"
#include "Program.h"

// These are the screen dimensions we use, for bigger screens the window is scaled up
unsigned const screenw {1280};
unsigned const screenh {720};

int main()
{   
    // The entiere program is represented by an instance of the Program class
    Program prog_example {screenw,screenh};

    // Run the main program loop
    prog_example.start();
    return 0;
}
