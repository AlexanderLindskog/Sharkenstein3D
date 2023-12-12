#include <SFML/Graphics.hpp>

#include "State.h"
#include "Hajscore.h"
#include "Game.h"
#include <fstream>
#include <string>
#include <iostream>
#include <tuple>
#include <vector>
#include <sstream>

Hajscore::Hajscore()
: State {"offspring.ogg"}, hajscores{}, font{}, score_text{}
{
    Hajscore::load_data();
    Hajscore::load_text();
}

void Hajscore::handle(sf::Event const& event, sf::RenderWindow& window)
{}

void Hajscore::update(sf::RenderWindow&, sf::Time const& t_delta)
{}

void Hajscore::render(sf::RenderWindow& window)
{
    //For the text: Set string, set char. size, set position, 
    //draw, repeat. 
    sf::Vector2u size {1280,720};
    score_text.setString("Hajscore");
    unsigned int width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setCharacterSize(size.y / 6);
    unsigned int height = score_text.getLocalBounds().height / 2;
    score_text.setPosition(width, height);
    window.draw(score_text);
    
    for (unsigned int i = 0; i < hajscores.size(); i++)
    {
        std::stringstream ss;
        ss << std::get<1>(hajscores[i]);
        std::string score_string = ss.str();
        score_text.setString(std::get<0>(hajscores[i]) + " : " + score_string);
        height += score_text.getLocalBounds().height;
        width = size.x / 2 - score_text.getLocalBounds().width / 2;

        score_text.setPosition(width, height);
        window.draw(score_text);
        if (i==4)
        {
            break;
        }
    }
}

void Hajscore::get_next_state(std::stack<std::shared_ptr<State>>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}

void Hajscore::load_data()
{
    //Load the data from the csv file "hajscore.csv".
    std::ifstream ip("resources/data/hajscore.csv");
    if(!ip.is_open()) 
    {
        std::ofstream HajscoreFile("resources/data/hajscore.csv");
        HajscoreFile.close();
        return;
    }
    std::string name {};
    std::string score {};
    
    //Only load the first 5 scores, if there is more than 5 scores.
    int i {0};
    while(ip.good())
    {
        i += 1;
        getline(ip, name, ',');
        if (name == "")
        {
            return;
        }
        getline(ip, score, '\n');
        hajscores.push_back(std::make_tuple(name, stoi(score)));
        if (i == 5)
        {
            break;
        }
    }
}
void Hajscore::load_text()
{
    if (!font.loadFromFile("resources/fonts/GresickMetal-51LXV.otf"))
    {
        std::cout << "Error loading font" << std::endl;
        return;
    } 
    score_text.setFont(font);
    score_text.setFillColor(sf::Color::White);
    score_text.setOutlineColor(sf::Color::Black);
    score_text.setOutlineThickness(2);
}
