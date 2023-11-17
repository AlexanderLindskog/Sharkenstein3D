#include <SFML/Graphics.hpp>
#include "Dynamic.h"
#include <vector>

#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile : public Dynamic
{
public:
    Projectile(double const, double const, std::string const&, double const&);

    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    void set_angle(double const&);
    void handle_collision(Game_Object* &) override;
private:
    
};

#endif