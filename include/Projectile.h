#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"
#include <vector>

class Projectile : public Dynamic
{
public:
    Projectile(float const, float const, Data&, Data_desc const&, float const& = 0);
    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> & game_objects) override;
    virtual std::string get_type_name() override;
private:
    
};

#endif