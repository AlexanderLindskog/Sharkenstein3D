#include "Projectile.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include "Melee.h"


Projectile::Projectile(double const x, double const y, std::string const& filename, double const& angle)
: Dynamic(x, y, filename, angle)
{
    radius = 20;
}

void Projectile::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    position_vec.x += 200 * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
    position_vec.y += 200 * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
}

void Projectile::handle_collision(Game_Object* game_object)
{
    if(typeid(*game_object) == typeid(Melee))
    {
        expired = true;
    }
}

void Projectile::map_collision(Map& map)
{   
    if( map.has_collided(get_position(), get_radius() ) == true)
    {   
        expired = true;
    }
}