#include "Game_Object_test.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef STATIC_TEST_H
#define STATIC_TEST_H

class Static_test : public Game_Object_test
{
public:
    Static_test(double const, double const, std::string const&);

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;


    
    

    virtual void update() = 0;
    //void collides();
    //void collision();
private:
    bool has_collided;
    //sf::Sprite sprite;
    //sf::Texture texture;

    //double x_pos;
    //double y_pos;
    
};

#endif