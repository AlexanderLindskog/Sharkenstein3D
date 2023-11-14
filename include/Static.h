#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef STATIC_H
#define STATIC_H

class Static : public Game_Object
{
public:
    Static(double const, double const, std::string const&);

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;
    virtual void update() = 0;
    //void collides();
    //void collision();
private:
    bool has_collided;

    
};

#endif