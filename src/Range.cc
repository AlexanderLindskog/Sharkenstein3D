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

    sf::Vector2f distance_vec {player_ptr->get_position() - position_vec};
    float distance_vec_lenght {static_cast<float>(sqrt(pow(distance_vec.x, 2) + pow(distance_vec.y, 2)))};
    
    
    int player_row { static_cast<int>(std::floor(player_ptr->get_position().x / (64*4)))};
    int player_col { static_cast<int>(std::floor(player_ptr->get_position().y / (64*4)))};

    int shark_row { static_cast<int>(std::floor(position_vec.x / (64*4)))};
    int shark_col { static_cast<int>(std::floor(position_vec.y / (64*4)))};

    sf::Vector2f copy_vec {position_vec};

    int difference_col {std::abs(player_col - shark_col)};
    int difference_row {std::abs(player_row - shark_row)};
    int n;

    if (difference_col < difference_row)
    {
        n = difference_row;
    }
    else
    {
        n = difference_col;
    }
    if(n <= 3)
    {
        set_angle(distance_vec);
        use_weapon(object_vector);
    }
    else
    {
        for(int i {1}; i <= n; ++i)
        {
            copy_vec += distance_vec / (static_cast<float>(n));
            int new_row { static_cast<int>(std::floor(copy_vec.y / (64*4)))};
            int new_col { static_cast<int>(std::floor(copy_vec.x / (64*4)))};
            if(map.map_tiles.at(new_col + map.col_nr * new_row)->description == '1')
            {
                break;
            }
            if(i == n)
            {
                position_vec += 200 * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
                set_angle(distance_vec);
                use_weapon(object_vector);
            }
        }
    }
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
