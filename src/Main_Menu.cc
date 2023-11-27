#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Game.h"
#include "Hajscore.h"
#include "Main_Menu.h"
#include <iostream>

using namespace std;


Main_Menu::Main_Menu()
: State {"menu_music.ogg"},
  game      {sf::Vector2f{500, 120}, sf::Vector2f{640, 100}, "resources/images/game_button.png"},
  haj_score {sf::Vector2f{500, 120}, sf::Vector2f{640, 250}, "resources/images/haj_score_button.png"}
{}

void Main_Menu::handle(sf::Event const& event)
{}

void Main_Menu::update(sf::RenderWindow& window, sf::Time const& t_delta)
{
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        sf::Vector2f click {sf::Mouse::getPosition(window)};
        
        if (haj_score.check_click(click))
        {
            haj_score.press();
        }
        else if (game.check_click(click))
        {
            game.press();
        }
    }
}

void Main_Menu::render(sf::RenderWindow& window)
{   
    game.render(window);
    haj_score.render(window);

    return;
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