#include <SFML/Graphics.hpp>

#include "Main_Menu.h"

using namespace std;


Main_Menu::Main_Menu()
    : button {sf::Vector2f{200, 150}, sf::Vector2f{360, 640}}
{
    //button = new Button{};
}

Main_Menu::~Main_Menu()
{
    //delete button;
}

void Main_Menu::handle(sf::Event const& event)
{
    if ( event.type == sf::Mouse::Left )
    {
        return;
    }
}

void Main_Menu::update(sf::Time const& t_delta)
{
    return;
}

void Main_Menu::render(sf::RenderTarget& window)
{
    button.render(window);
    return;
}