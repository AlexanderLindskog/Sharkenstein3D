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
#include <sstream>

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
    //if (event.type == sf::Event::KeyPressed)
      //  {
            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode < 128)
                {
                    input_text += static_cast<char>(event.text.unicode);
                }
            }
        //}
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Backspace))
        {
            input_text.pop_back();
        }
}

void New_hajscore::update(sf::RenderWindow&, sf::Time const& t_delta)
{}

void New_hajscore::render(sf::RenderWindow& window)
{
    sf::Vector2u size = window.getSize();
    std::stringstream ss;
    ss << "Your score: " << incoming_score;
    score_text.setString(ss.str());
    unsigned int width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setCharacterSize(size.y / 6);
    unsigned int height = score_text.getLocalBounds().height / 2;
    score_text.setPosition(width, height);
    score_text.setFillColor(sf::Color::White);
    window.draw(score_text); 

    score_text.setString("Enter your name:");
    
    height += score_text.getLocalBounds().height;
    score_text.setCharacterSize(size.y / 6);
    width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setPosition(width, height);
    window.draw(score_text); 
    
    score_text.setString(input_text);
    height += score_text.getLocalBounds().height;
    width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setPosition(width, height);
    score_text.setColor(sf::Color::Red);
    window.draw(score_text);

    score_text.setString("Press Enter to save");
    height += score_text.getLocalBounds().height;
    width = size.x / 2 - score_text.getLocalBounds().width / 2;
    score_text.setPosition(width, height);
    score_text.setFillColor(sf::Color::White);
    window.draw(score_text);
    
}

void New_hajscore::get_next_state(std::stack<State*>& states)
{   if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
        {
            return;
        }
    if (hajscores.empty())
    { 
        states.pop();
        states.push(new Hajscore {input_text, incoming_score});
    }
    else if (std::get<1>(hajscores.back()) >= incoming_score)
    {
        states.pop();
        states.push(new Hajscore {input_text, incoming_score});
    }
    else if (std::get<1>(hajscores.back()) < incoming_score)
    {
        states.pop();
        states.push(new Hajscore {});
    }
}

void New_hajscore::load_data()
{
    std::ifstream ip("resources/hajscore.csv");
    if(!ip.is_open())
    {
        std::ofstream HajscoreFile("resources/hajscore.csv");
        HajscoreFile.close();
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