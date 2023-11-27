#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"
#include <vector>

class Projectile : public Dynamic
{
public:
    Projectile(double const, double const, std::string const&, double const&);

    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> & game_objects) override; 
private:
    
};

#endif