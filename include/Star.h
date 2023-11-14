#include "Static.h"
#include <SFML/Graphics.hpp>

#ifndef STAR_H
#define STAR_H

class Star : public Static
{
public:
    Star(double const, double const, std::string const&);

    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;
    void update() override;
    void collides();
    void collision();
private:
    bool has_collided;
    
};

#endif