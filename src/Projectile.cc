#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <memory>
#include "Melee.h"
#include "Explosion.h"
#include "Projectile.h"
#include "Player.h"
#include "Boss.h"
#include "Range.h"
#include "Data.h"

Projectile::Projectile(float const x, float const y, Data& game_data, Data_desc const& description, float const& angle)
: Dynamic(x, y, game_data, description, angle)
{
    radius = 20;
}

void Projectile::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    position_vec.x += 500 * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
    position_vec.y += 500 * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
}

void Projectile::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if(typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Range) || typeid(*game_object) == typeid(Boss) ||typeid(*game_object) == typeid(Player))
    {
        expired = true;
        //Data_desc test{"1", "2"};
        object_vector.push_back(std::make_shared<Explosion>(position_vec.x, position_vec.y, game_data, Data_desc {"explosion", "2"}, 0));
    }
}

void Projectile::map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{   
    if( map.has_collided(get_position().x, get_position().y, get_radius() ) == true)
    {   
        expired = true;
        //Data_desc test{"1", "2"};
        object_vector.push_back(std::make_shared<Explosion>(position_vec.x, position_vec.y, game_data, Data_desc {"explosion", "2"}, 0));
    }
}

std::string Projectile::get_type_name() 
{
    return "projectile";
}
