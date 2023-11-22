#include <SFML/Graphics.hpp>

#include "State.h"
#include "New_hajscore.h"
#include "Hajscore.h"
#include "Game.h"
#include <fstream>
#include <string>
#include <iostream>
#include <tuple>
#include <vector>

New_hajscore::New_hajscore(int init_incomingscore)
: State {}, incoming_score {init_incomingscore}, new_name {""}, new_name_bool {false}, saved {false}, next_state {false}
{
    New_hajscore::load_data();
    New_hajscore::load_text();

}

New_hajscore::New_hajscore()
: State {}, incoming_score {-1}, new_name {""}, new_name_bool {false}, saved {false}
{
    New_hajscore::load_data();
    New_hajscore::load_text();
}

void New_hajscore::handle(sf::Event const& event)
{
    if (event.type == sf::Event::KeyPressed)
        {
            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode < 128)
                {
                    input_text += static_cast<char>(event.text.unicode);
                }
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Backspace))
        {
            input_text.pop_back();
        }
}

void New_hajscore::update(sf::RenderWindow&, sf::Time const& t_delta)
{}

void New_hajscore::render(sf::RenderWindow& window)
{
    sf::Vector2u size = window.getSize();
    input_text_bool = true;
    score_text.setString("Enter your name");
    unsigned int width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setCharacterSize(size.y / 6);
    unsigned int height = score_text.getLocalBounds().height / 2;
    score_text.setPosition(width, height);
 
        window.draw(score_text);
        std::cout << input_text << std::endl;
        score_text.setString(input_text);
        height += score_text.getLocalBounds().height / 2;
        window.draw(score_text);
    /*if (sf::Event::TextEntered)
    {
        sf::Event event {};
        if (event.text.unicode == 128)
        {
            char inputChar = static_cast<char>(event.text.unicode);
            std::cout << inputChar << std::endl;
            input_text += inputChar;
        }
    }
    */
    
}

void New_hajscore::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
    {
        states.pop();
        states.push(new Hajscore {new_name, incoming_score});
    }
}

void New_hajscore::load_data()
{
    std::ifstream ip("resources/hajscore.csv");
    if(!ip.is_open()) std::cout << "Error: File open" << std::endl;
    std::string name {};
    std::string score {};
    std::tuple hajscore {};
    
    while(ip.good())
    {
        getline(ip, name, ',');
        getline(ip, score, '\n');
        hajscores.push_back(std::make_tuple(name, score));
    }
}
void New_hajscore::load_text()
{
    if (!font.loadFromFile("resources/GresickMetal-51LXV.otf"))
    {
        std::cout << "Error loading font" << std::endl;
        return;
    } 
    score_text.setFont(font);
    score_text.setFillColor(sf::Color::White);
    score_text.setOutlineColor(sf::Color::Black);
    score_text.setOutlineThickness(2);
}