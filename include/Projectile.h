#include <SFML/Graphics.hpp>
#include "Dynamic.h"

#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile : public Dynamic
{
public:
    Projectile(double const, double const, std::string const&);

    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;
    sf::Vector2f get_position();
    void set_position(sf::Vector2f const& position);
    void update() override;
    void set_rotation(double const&);
    //void collides();
    //void collision();
private:
    double rotate;
    //bool has_collided;
    
};

#endif