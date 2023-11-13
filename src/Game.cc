#include <vector>
#include <SFML/Graphics.hpp>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"
#include "Game.h"
#include "Hajscore.h"


Game::Game() : map{}, player{}, game_objects{}
{

}

Game::~Game() {}

void Game::handle(sf::Event event)
{

}

void Game::update(sf::Time t_delta)
{

}

void Game::render(sf::RenderWindow& window)
{
    sf::CircleShape circle1 {50};
    circle1.setOrigin(25,25);
    circle1.setPosition(300,300);
    circle1.setFillColor(sf::Color::Green);
    window.draw(circle1);

}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::H))
    {
        states.pop();
        states.push(new Hajscore{});
    }
}