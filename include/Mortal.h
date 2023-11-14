#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef MORTAL_H
#define MORTAL_H

class Mortal : public Dynamic
{
public:
    Mortal(double const, double const, std::string const&);

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;
    virtual sf::Vector2f get_position() = 0;

    virtual void update() = 0;

    //virtual bool collides();
    //virtual void collision();
protected:
    
};

#endif

