#include "Range.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include "Map.h"
#include "Projectile.h"
#include <cmath>
#include <vector>

Range::Range(double const x, double const y, std::string const& filename,
            double const& theta, Player* p_ptr, Map const& map)
: Enemy{x, y, filename, theta, 2, 0, p_ptr, map}
{}

void Range::handle_collision(Game_Object* game_object)
{
    
    if(typeid(*game_object) == typeid(Projectile))
    {
        if (hp != 1)
        {
            hp -= 1;
        }
        else
        {
            expired = true;
        }
    }
}

void Range::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    weapon_cooldown -= t_delta.asSeconds();
    search(t_delta, object_vector);
}

void Range::get_next_movement(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    if (!n_terms(n))
    {
        position_vec += 200 * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
    }
    set_angle(distance_vec);
    use_weapon(object_vector);
}

void Range::set_angle(sf::Vector2f const& vec)
{
    if (vec.x < 0)
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI + 90;
    }
    else
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI - 90;
    }
}

void Range::use_weapon(std::vector<Game_Object*> & object_vector)
{
    if (weapon_cooldown <= 0)
    {
        sf::Vector2f offset {};
        offset.x = 2 * radius * cos(angle * M_PI / 180 + M_PI_2);
        offset.y = 2 * radius * sin(angle * M_PI / 180 + M_PI_2);
        offset += position_vec;

        Game_Object* projectile = new Projectile{offset.x, offset.y, "resources/images/missile.png", angle + 90};
        object_vector.push_back(projectile);
        
        weapon_cooldown = 1;
    }
}

bool Range::n_terms(int const n)
{
    return n <= 3;
}
