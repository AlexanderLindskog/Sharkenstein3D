
#include <SFML/Graphics.hpp>
#include "Game_Object_test.h"

#ifndef STAR_H
#define STAR_H

class Star : public Game_Object_test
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
    //sf::Sprite sprite;
    //sf::Texture texture;

    //double x_pos;
    //double y_pos;
    
};

#endif