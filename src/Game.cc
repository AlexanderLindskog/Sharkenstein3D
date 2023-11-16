#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"
#include "Game.h"
#include "Hajscore.h"

unsigned const screenw {1280};
unsigned const screenh {720};


Game::Game() : State{}, map{}, game_objects{}, view{sf::Vector2f(100.f,100.f),sf::Vector2f(screenw,screenh)}
{
    //I initieringslistan tar jag bort view{} när
    //jag byter ställe på view{}
}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::Time const& t_delta)
{
    
}

void Game::render(sf::RenderWindow& window)
{   
    //När view läggs här har jag inte stött på några problem
    /*
    sf::View view;
    view.setSize(screenw,screenh);
    view.setCenter(100.f,100.f);
    */
    window.setView(view);
    
    //std::cout << "Ny frame" << std::endl;
    for (auto & thing : map.map_tiles)
    {   
        //std::cout << "Renderar1" << std::endl;
        window.draw(thing->sprite);
        //std::cout << "Renderar2" << std::endl;
    }
    window.setView(window.getDefaultView());
}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}