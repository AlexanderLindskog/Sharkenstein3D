#include <SFML/Graphics.hpp>

#include "State.h"
#include "Hajscore.h"
#include "Game.h"

Hajscore::Hajscore()
: State {}
{}

void Hajscore::handle(sf::Event const& event)
{}

void Hajscore::update(sf::RenderWindow&, sf::Time const& t_delta)
{}

void Hajscore::render(sf::RenderWindow& window)
{
    sf::CircleShape circle1 {100};
    circle1.setOrigin(25,25);
    circle1.setPosition(300,300);
    circle1.setFillColor(sf::Color::Blue);
    window.draw(circle1);
}

void Hajscore::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}