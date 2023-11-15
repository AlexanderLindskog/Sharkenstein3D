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


Game::Game() : State{}, map{}, game_objects{}, view{}
{
    view.setSize(screenw,screenh);

}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::Time const& t_delta)
{
    
}

void Game::render(sf::RenderWindow& window)
{   
    //sf::View view;
    view.setCenter(100.f,100.f);
    window.setView(view);
    std::cout << "Ny Renderar" << std::endl;
    for (auto & thing : map.map)
    {   
        std::cout << "2Renderar" << std::endl;
        window.draw(thing->sprite);
        std::cout << "Renderar" << std::endl;
    }
    window.setView(window.getDefaultView());

    /*
    sf::CircleShape circle1 {50};
    circle1.setOrigin(25,25);
    circle1.setPosition(300,300);
    circle1.setFillColor(sf::Color::Green);
    window.draw(circle1);
    */
}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}