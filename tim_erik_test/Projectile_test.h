#include <SFML/Graphics.hpp>
#include "Game_Object_test.h"

#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile_test : public Game_Object_test
{
public:
    Projectile_test(double const, double const, std::string const&);

    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;
    sf::Vector2f get_position();
    void set_position(sf::Vector2f const& position);


    
    

    void update() override;
    //void collides();
    //void collision();
private:
    //bool has_collided;
    //sf::Sprite sprite;
    //sf::Texture texture;

    //double x_pos;
    //double y_pos;
    
};

#endif