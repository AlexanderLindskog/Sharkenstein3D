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
protected:
    int stars_left;
    std::stack<Weapon*> weapon;
};

#endif