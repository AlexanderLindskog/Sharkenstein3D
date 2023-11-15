#include <SFML/Graphics.hpp>
#include "Mortal.h"
#include <string>

#ifndef PLAYER_H
#define PLAYER_H

class Player : public Mortal
{
public:
    Player(double const, double const, std::string const&);

    void update() override;
    sf::Vector2f get_position() override;
    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;

private:
 
};

#endif