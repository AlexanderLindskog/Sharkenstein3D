#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Game.h"
#include "Hajscore.h"
#include "Main_Menu.h"
#include "Credits.h"
#include <iostream>

using namespace std;


Main_Menu::Main_Menu()
: State {"menu_music.ogg"},
  game          {sf::Vector2f{220, 76}, sf::Vector2f{1016, 263}, "resources/images/buttonstart1.png"},
  haj_score     {sf::Vector2f{220, 76}, sf::Vector2f{1016, 350}, "resources/images/hajscore1.png"},
  background    {sf::Vector2f{1280, 720}, sf::Vector2f{640, 360}, "resources/images/mainmenu2.png"},
  credits       {sf::Vector2f{220, 76}, sf::Vector2f{1016, 437}, "resources/images/credits1.png"},
  exit_game     {sf::Vector2f{220, 76}, sf::Vector2f{1016, 524}, "resources/images/exit1.png"},
  description   {sf::Vector2f{332, 200}, sf::Vector2f{240, 320}, "resources/images/description.png"},
  view          {sf::Vector2f(1280/2, 720/2), sf::Vector2f(1280, 720)}
{

}

void Main_Menu::handle(sf::Event const& event)
{}

void Main_Menu::update(sf::RenderWindow& window, sf::Time const& t_delta)
{
    //window.setView(view);
    
    // Check if any of the buttons on the menu has been pressed.
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        // Where in the window did the player click
        sf::Vector2f click {window.mapPixelToCoords(sf::Mouse::getPosition(window))};

        // Check if the player clicked on any of the buttons
        haj_score.handle_click(click);
        game.handle_click(click);
        exit_game.handle_click(click);
        credits.handle_click(click);
    }
}

void Main_Menu::render(sf::RenderWindow& window)
{   
    window.setView(view);
    std::cout << "kom hit" << std::endl;
    // Set the positio of the text, and draw it

    // draw the buttons
    game.render(window);
    background.render(window);
    haj_score.render(window);
    credits.render(window);
    exit_game.render(window);
    description.render(window);
}

void Main_Menu::get_next_state(std::stack<std::shared_ptr<State>>& states)
{
    // If any of the buttons has been pressed add a new state, to the state stack
    if (haj_score.is_pressed())
    {
        states.push(std::make_shared<Hajscore>());
    }
    else if (credits.is_pressed())
    {
        states.push(std::make_shared<Credits>());
    }
    else if (game.is_pressed())
    {
        states.push(std::make_shared<Game>());
    }
    else if (exit_game.is_pressed())
    {
        states.pop();
    }
}
