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
#include "Enemy.h"
#include "Melee.h"
#include "Hajscore.h"
#include "Power_Up.h"
#include "Chainpowerup.h"



unsigned const screenw {1280};
unsigned const screenh {720};


Game::Game() : State{}, textures{}, map{textures}, player{}, game_objects{}, view{sf::Vector2f(100.f,100.f),sf::Vector2f(screenw,screenh)}
{
    this->load_textures();
    view.zoom(1.f);

    // en ruta 64*4 = 256
    for (Map_Tile* & map_tile : map.map_tiles)
    {   
        int current_x = (map_tile -> x)*4*64 + 2*64;
        int current_y = (map_tile -> y)*4*64 + 2*64;

        switch (map_tile -> description)
        {
        case '2':
            // lägg in stjärnor på plater där det står 2
            game_objects.push_back(new Star{current_x, current_y, "resources/images/star.png", 0});
            break;
        case '3':
            // lägg in hajar på platser där det står 3
            game_objects.push_back(new Melee{current_x, current_y, "resources/images/shark.png", 0});
            break;
        case '4':
            // lägg till spelare på platser där det står 4
            player = new Player{current_x, current_y, "resources/images/shooter.png", 0, game_objects};
            game_objects.push_back(player);
            break;
        case '5':
            // lägg in powerup på plater där det står 5
            game_objects.push_back(new Power_Up{current_x, current_y, "resources/images/insta_kill.png", 0});
            break;
        default:
            break;
        }
    }
}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    /*
    std::cout << "Before updating game objects in Game::update" << std::endl;

    for (auto it = game_objects.begin(); it != game_objects.end();)
    {
        Game_Object* game_object = *it;

        // Check if the game object is valid
        if (game_object)
        {
            // Debug output specific to the type of the game object
            std::cout << "Updating game object of type: " << typeid(*game_object).name() << std::endl;

            // Your existing code for updating game objects

            // Increment the iterator only if the object is not deleted
            ++it;
        }
        else
        {
            // Remove invalidated pointers from the vector
            it = game_objects.erase(it);
        }
    }

    std::cout << "After updating game objects in Game::update" << std::endl;
    */

    std::vector<Game_Object*> new_game_objects {};

    // Check and handle collisions
    for (unsigned i { 0 }; i < game_objects.size(); ++i)
    {
        for (unsigned j { i + 1 }; j < game_objects.size(); ++j)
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
    view.setCenter(player->get_position());
    window.setView(view);
    
    // Map
    for (Map_Tile* & thing : map.map_tiles)
    {   
        window.draw(thing->sprite);
    }

    // Game_Object
    for (auto game_object : game_objects)
    {
        game_object->render(window);
    }

    // HUD
    player->render_hud(window);

    window.setView(window.getDefaultView());
    return;
}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
    if (player->has_won())
    {
        states.pop();
        states.push(new Hajscore {});
    }
    if (player->is_dead())
    {
        states.pop();
        states.push(new Hajscore {});
    }
}

void Game::load_textures()
{
    textures["cobble"].loadFromFile("resources/images/cobblestone.png");
    textures["brick"].loadFromFile("resources/images/bricks.png");
}