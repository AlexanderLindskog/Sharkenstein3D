#include <SFML/Graphics.hpp>

#include "State.h"
#include "Hajscore.h"
#include "Game.h"
#include <fstream>
#include <string>
#include <iostream>
#include <tuple>
#include <vector>

Hajscore::Hajscore(std::string init_new_name, int init_incomingscore)
: State {}, incoming_score {init_incomingscore}, new_name {""}, new_name_bool {false}, saved {false}
{
    Hajscore::load_data();
    Hajscore::load_text();
}

Hajscore::Hajscore()
: State {}, incoming_score {-1}, new_name {""}, new_name_bool {false}, saved {false}
{
    Hajscore::load_data();
    Hajscore::load_text();
}

void Hajscore::handle(sf::Event const& event)
{}

void Hajscore::update(sf::RenderWindow&, sf::Time const& t_delta)
{}

void Hajscore::render(sf::RenderWindow& window)
{
    sf::Vector2u size = window.getSize();
    score_text.setString("Hajscore");
    unsigned int width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setCharacterSize(size.y / 6);
    unsigned int height = score_text.getLocalBounds().height / 2;
    score_text.setPosition(width, height);
    window.draw(score_text);
    
    //score_text.setPosition(width / 2 - score_text.getLocalBounds().width / 2, height / 2 - score_text.getLocalBounds().height / 2);

    for (unsigned int i = 0; i < 5; i++)
    {
        score_text.setString(std::get<0>(hajscores[i]) + " : " + std::get<1>(hajscores[i]));
        height += score_text.getLocalBounds().height;
        width = size.x / 2 - score_text.getLocalBounds().width / 2;

        score_text.setPosition(width, height);
        window.draw(score_text);
    }
    /*
    if (new_name_bool && !saved)
    {
        remove("resources/hajscore.csv");
        std::ofstream HajscoreFile("resources/hajscore.csv");
        for (int i = 0; i < hajscores.size(); i++)
        {
            HajscoreFile << std::get<0>(hajscores[i]) << "," << std::get<1>(hajscores[i]) << '\n';
        }
        HajscoreFile.close();
        saved = true;
    }
    */
}

void Hajscore::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}

void Hajscore::load_data()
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
void Hajscore::load_text()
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