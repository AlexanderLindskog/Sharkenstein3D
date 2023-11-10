#include <vector>
#include <SFML/Graphics.hpp>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"
#include "Game.h"


Game::Game() : map{}, player{}, game_objects{}
{
    // Nedan ska först kartan läsas in, gameobjects skapas på repsektive plats

}

void Game::handle(sf::Event event)
{
    // här ska all input hanteras
}

void Game::update(sf::Time t_delta)
{
    // här ska all logik ske
    // t.ex. flytta alla objekt, räkna ut kollision, hantera kollision, ta bort element
}

void Game::render(sf::RenderWindow& window)
{
    // rita ut alla relevanta saker i fönstret
}