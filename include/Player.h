#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <stack>

#include "Mortal.h"
#include "Weapon.h"

class Player : public Mortal
{
public:
    Player(double const, double const, std::string const&, double const&);

    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    void handle_collision(Game_Object*) override;
    void map_collision(Map& map, std::vector<Game_Object*> & game_objects) override; 
    sf::Vector2f get_next_movement(sf::Time const&);
    bool has_won() const;
    bool is_dead() const;
    void set_position(double const, double const);
protected:
    int stars_left;
    std::stack<Weapon*> weapon;
    sf::Vector2f next_movement;
    bool won_game;
};

#endif