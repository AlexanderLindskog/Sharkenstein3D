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

Hajscore::Hajscore(std::string init_new_name, int init_incomingscore)
: State {}, incoming_score {init_incomingscore}, new_name {init_new_name}, new_name_bool {true}, saved {false}
{
    std::cout << incoming_score << std::endl;
    Hajscore::load_data();
    Hajscore::load_text();

    std::vector<std::tuple<std::string, int>> temp_hajscores;
    if (hajscores.size() > 0)
    {
        for (int i = 0;i < hajscores.size(); i++)
        {
            if (std::get<1>(hajscores[i]) > init_incomingscore)
            {
                temp_hajscores.push_back(hajscores[i]);
            }
            else
            {
                temp_hajscores.push_back(std::make_tuple(new_name, incoming_score));
                for (int j {i}; j < hajscores.size(); j++)
                {
                    temp_hajscores.push_back(hajscores[j]);
                }
                break;
            }
        if (temp_hajscores.size() == hajscores.size())
        {
            temp_hajscores.push_back(std::make_tuple(new_name, incoming_score));
        }
        }
    }
    else if (hajscores.size() == 0 && new_name_bool == false)
    {
        temp_hajscores.push_back(std::make_tuple(new_name, incoming_score));
    }
    hajscores = temp_hajscores;

    Hajscore::save_data();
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
    /*
    if (new_name_bool && !saved)
    {
        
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
    if(!ip.is_open()) 
    {
        Hajscore::save_data();
        return;
    }
    std::string name {};
    std::string score {};
    std::tuple hajscore {};
    
    while(ip.good())
    {
        getline(ip, name, ',');
        if (name == "")
        {
            return;
        }
        getline(ip, score, '\n');
        hajscores.push_back(std::make_tuple(name, stoi(score)));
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

void Hajscore::save_data()
{
    
    if (!remove("resources/hajscore.csv"))
    {
        std::cout << "Error removing file" << std::endl;
        std::ofstream HajscoreFile("resources/hajscore.csv");
        HajscoreFile.close();
    }
    if (hajscores.size() == 0)
    {
        return;
    }
    std::ofstream HajscoreFile("resources/hajscore.csv");
    if (hajscores.size() > 0)
    {
        for (int i = 0; i < hajscores.size(); i++)
        {
            HajscoreFile << std::get<0>(hajscores[i]) << "," << std::get<1>(hajscores[i]) << '\n';
        }
    }
    else
    {
        return;
    }

    /*else
    {
        for (int i = 0; i < 5; i++)
        {
            std::cout << "Här borde jag inte komma in" << std::endl;
            HajscoreFile << std::get<0>(hajscores[i]) << "," << std::get<1>(hajscores[i]) << '\n';
        }
    }*/
    HajscoreFile.close();
}