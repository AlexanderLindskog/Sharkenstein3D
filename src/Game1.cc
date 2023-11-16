#include <vector>
#include <SFML/Graphics.hpp>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"
#include "Game.h"
#include "Hajscore.h"


// Inside the Game class definition:
class Game
{
private:
    // Other members...

    // Helper function to safely delete game objects
    void deleteGameObjects();

public:
    // Other member functions...

    ~Game(); // Destructor to clean up allocated memory
};

// Implementation of the Game class:

Game::~Game()
{
    deleteGameObjects();
}

void Game::deleteGameObjects()
{
    for (auto game_object : game_objects)
    {
        delete game_object;
    }
    game_objects.clear();
}

Game::Game() : State{}, map{}, game_objects{}
{
    game_objects.push_back(new Player{50, 69, "resources/images/shark.png", 0});
    game_objects.push_back(new Star{320, 320, "resources/images/star.png", 0});
}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    vector<Game_Object*> new_game_objects {};

    // Check and handle collisions
    for (unsigned i { 0 }; i < game_objects.size(); ++i)
    {
        for (unsigned j { i + 1 }; j < game_objects.size(); ++j)
        {
            if (game_objects.at(i)->has_collided(game_objects.at(j)))
            {
                game_objects.at(i)->collision(game_objects.at(j));
                game_objects.at(j)->collision(game_objects.at(i));
            }
        }
    }

    // Check and handle collision with walls
    for (auto game_object : game_objects)
    {
        game_object->map_collision(map);
    }

    // Update time-related and create new objects
    for (auto game_object : game_objects)
    {
        game_object->update(t_delta, new_game_objects);
    }

    // Delete game objects marked as expired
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

    // Add new objects to the vector
    game_objects.insert(game_objects.end(),
                        new_game_objects.begin(),
                        new_game_objects.end());
}

void Game::render(sf::RenderWindow& window)
{
    for (auto game_object : game_objects)
    {
        game_object->render(window);
    }
}

void Game::get_next_state(std::stack<State*>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
}