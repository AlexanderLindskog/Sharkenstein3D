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


Game::Game() : State{}, map{}, game_objects{}, view{sf::Vector2f(500.f,700.f),sf::Vector2f(screenw,screenh)}
{

    view.zoom(2.0f);

}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    
}

void Game::render(sf::RenderWindow& window)
{   
    
    window.setView(view);
    for (auto & thing : map.map)
    {   
        window.draw(thing->sprite);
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