#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Game.h"
#include "Hajscore.h"
#include "Main_Menu.h"
#include <iostream>

using namespace std;


Main_Menu::Main_Menu()
: State {"menu_music.ogg"},
  game          {sf::Vector2f{500, 120}, sf::Vector2f{640, 100}, "resources/images/door1.png"},
  haj_score     {sf::Vector2f{500, 120}, sf::Vector2f{640, 250}, "resources/images/haj_score_button.png"},
  font          {},
  description   {},
  view          {sf::Vector2f(1280/2, 720/2), sf::Vector2f(1280, 720)}
{
    set_up_text();
}

void Main_Menu::handle(sf::Event const& event)
{}

void Main_Menu::update(sf::RenderWindow& window, sf::Time const& t_delta)
{
    window.setView(view);
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        sf::Vector2f click {window.mapPixelToCoords(sf::Mouse::getPosition(window))};
        haj_score.handle_click(click);
        game.handle_click(click);
    }
}

void Main_Menu::render(sf::RenderWindow& window)
{   
    window.setView(view);
    
    description.setPosition(sf::Vector2f(640,360));
    game.render(window);
    haj_score.render(window);
    window.draw(description);
}

void Main_Menu::get_next_state(std::stack<std::shared_ptr<State>>& states)
{
    if (haj_score.is_pressed())
    {
        states.push(std::make_shared<Hajscore>());
    }
    else if (game.is_pressed())
    {
        states.push(std::make_shared<Game>());
    }
}

void Main_Menu::set_up_text()
{
    if (!font.loadFromFile("resources/fonts/SuperMario256.ttf")) 
    std::cout << "Error loading font" << std::endl;

    description.setString(L"move:\t\t\tWASD\nturn:\t\t\t<-, ->\nturn slower:\tshift + <-, shift + ->\nshoot:\t\t\tspace");
    description.setFont(font);
    description.setFillColor(sf::Color::White);
    description.setOutlineColor(sf::Color::Red);
    description.setOutlineThickness(2);
    description.setPosition(0,0);
    description.setOrigin(0,0);
}