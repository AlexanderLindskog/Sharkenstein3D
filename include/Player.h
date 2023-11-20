#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Mortal.h"
#include <string>
#include <vector>

class Player : public Mortal
{
public:
    Player(double const, double const, std::string const&, double const&);

    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    void handle_collision(Game_Object*) override;
    void map_collision(Map& map) override; 
    sf::Vector2f get_next_movement(sf::Time const&);
private:
    sf::Vector2f next_movement;
};

#endif