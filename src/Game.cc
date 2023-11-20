#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>

#include "Game_Object.h"
#include "Star.h"
#include "Player.h"
#include "Projectile.h"
#include "Static.h"
#include "Dynamic.h"
#include "Mortal.h"
#include "Map.h"
#include "State.h"
#include "Game.h"
#include "Map.h"

unsigned const screenw {1280};
unsigned const screenh {720};


Game::Game() : State{}, textures{}, map{textures}, game_objects{}, view{sf::Vector2f(100.f,100.f),sf::Vector2f(screenw,screenh)}
{
    //textures["cobble"];
    this->load_textures();
    view.zoom(1.f);
    player = new Player{300, 500, "resources/images/shark.png", 0};
    game_objects.push_back(player);
    game_objects.push_back(new Star{320, 320, "resources/images/star.png", 0});
    game_objects.push_back(new Star{600, 600, "resources/images/star.png", 0});
    game_objects.push_back(new Star{1000, 300, "resources/images/star.png", 0});
    game_objects.push_back(new Star{1000, 600, "resources/images/star.png", 0});
    game_objects.push_back(new Star{300, 600, "resources/images/star.png", 0});
}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    std::vector<Game_Object*> new_game_objects {};

    // Check and handle collisions
    for (unsigned i { 0 }; i < game_objects.size(); ++i)
    {
        for (unsigned j { i + 1 }; j < game_objects.size() - 1; ++j)
        {
            if (game_objects.at(i)->has_collided(game_objects.at(j)))
            {
                game_objects.at(i)->handle_collision(game_objects.at(j));
                game_objects.at(j)->handle_collision(game_objects.at(i));
            }
        }
    }



    // Update time related and create new objects
    for (Game_Object* game_object : game_objects)
    {
        game_object->update(t_delta, new_game_objects);
    }

    // Check and handle collision with walls
    for (auto game_object : game_objects)
    {
        game_object->map_collision(map);
    }

    // Delete game objects
    for (unsigned i { 0 }; i < game_objects.size();)
    {
        if (game_objects.at(i)->is_expired())
        {
            std::cout << "ta bort" << std::endl;
            std::swap(game_objects.at(i), game_objects.back());
            delete game_objects.back();
            game_objects.pop_back();
        }
        else
        {
            ++i;
        }
    }

    // Add new objects to objects
    game_objects.insert(game_objects.end(),
                        new_game_objects.begin(),
                        new_game_objects.end());

    return;
}

void Game::render(sf::RenderWindow& window)
{   
    //När view läggs här har jag inte stött på några problem
    /*
    sf::View view;
    view.setSize(screenw,screenh);
    view.setCenter(100.f,100.f);
    */
    view.setCenter(player->get_position());
    window.setView(view);
    
    //std::cout << "Ny frame" << std::endl;
    for (Map_Tile* & thing : map.map_tiles)
    {   
        //std::cout << "Renderar1" << std::endl;
        window.draw(thing->sprite);
        //std::cout << "Renderar2" << std::endl;
    }

    for (auto game_object : game_objects)
    {
        game_object->render(window);
    }

    window.setView(window.getDefaultView());
    return;
}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}

void Game::load_textures()
{
    textures["cobble"].loadFromFile("resources/images/cobblestone.png");
    textures["brick"].loadFromFile("resources/images/bricks.png");
}