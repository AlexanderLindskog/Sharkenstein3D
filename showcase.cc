#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

unsigned const screenw {640};
unsigned const screenh {640};
//unsigned const grid_size {10};
//float const radius {screenw / ( grid_size * 4)};

class program
{   
    public:
        sf::RenderWindow window;
        bool progIsRunning;
        //sf::CircleShape grid[grid_size][grid_size];

        program() : progIsRunning{true}, window{sf::VideoMode(screenw, screenh), "Exempel"}
        {

        }

        ~program() = default;

        /*
        void handle_draw()
        {
            for (int i = 0; i < grid_size; i++)
            {   
                for (int j = 0; j < grid_size; j++)
                {
                    window.draw(grid[i][j]);          
                }
            }
            return;
        }
        */

        void start()
        {   
            /*
            sf::Vector2u size {window.getSize()};
            for (int i = 0; i < grid_size; i++)
            {   
                for (int j = 0; j < grid_size; j++)
                {
                    grid[i][j] = sf::CircleShape {radius};
                    grid[i][j].setOrigin(radius,radius);
                    grid[i][j].setPosition( size.y / (2 * grid_size) + i * size.y / grid_size, 
                                            size.x / (2 * grid_size) + j * size.x / grid_size);
                    grid[i][j].setFillColor(sf::Color::Green);
                }
            }
            grid[1][2].setFillColor(sf::Color::Blue);
            */

            while ( progIsRunning )
            {
                sf::Event event;
                while (window.pollEvent(event))
                {
                    if (event.type == sf::Event::Closed 
                        || event.key.code == sf::Keyboard::Escape)
                    {
                        progIsRunning = false;
                        window.close();
                    }
                }
                window.clear();
                //handle_draw();
                window.display();
            }
        }
};

int main()
{
    program prog_example {};
    prog_example.start();
    return 0;
}
