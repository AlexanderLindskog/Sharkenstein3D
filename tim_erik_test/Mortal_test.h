#include "Dynamic_test.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef MORTAL_TEST_H
#define MORTAL_TEST_H

class Mortal_test : public Dynamic_test
{
public:
    Mortal_test(double const, double const, std::string const&);

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;
    virtual sf::Vector2f get_position() = 0;

    virtual void update() = 0;

    //virtual bool collides();
    //virtual void collision();
protected:
    
};

#endif