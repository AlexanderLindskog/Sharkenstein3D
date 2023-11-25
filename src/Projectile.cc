#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include "Melee.h"
#include "Explosion.h"
#include "Projectile.h"
#include "Player.h"
#include "Boss.h"
#include "Range.h"
#include "Data.h"

Projectile::Projectile(double const x, double const y, Data& game_data, double const& angle)
: Dynamic(x, y, game_data, angle)
{
    set_up_sprite(game_data.textures["star"], sprite);
    
    //radius = 20;
    //sprite.sf::Sprite::setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
}

void Projectile::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    position_vec.x += 500 * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
    position_vec.y += 500 * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();

    if(expired)
    {
        Game_Object* explosion = new Explosion{position_vec.x, position_vec.y, game_data, 0};
        object_vector.push_back(explosion);
    }
}

void Projectile::handle_collision(Game_Object* game_object, std::vector<Game_Object*> & object_vector)
{
    if(typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Range) || typeid(*game_object) == typeid(Boss) ||typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
}

void Projectile::map_collision(Map& map,std::vector<Game_Object*> & object_vector)
{   
    if( map.has_collided(get_position().x, get_position().y, get_radius() ) == true)
    {   
        expired = true;
        Game_Object* explosion = new Explosion{position_vec.x, position_vec.y, game_data, 0};
        object_vector.push_back(explosion);
    }
}