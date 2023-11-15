#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef DYNAMIC_H
#define DYNAMIC_H

class Dynamic : public Game_Object
{
public:
    Dynamic(double const, double const, std::string const&);

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;
    virtual sf::Vector2f get_position() = 0;
    virtual void update() = 0;

    //virtual bool collides();
    //virtual void collision();
protected:
    
};

#endif // Dynamic