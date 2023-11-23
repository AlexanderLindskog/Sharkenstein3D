#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>
#include <typeinfo>

#include "Melee.h"
#include "Star.h"
#include "Player.h"
#include "Projectile.h"
#include "Rocket_Launcher.h"
#include "Power_Up.h"
#include "Chainpowerup.h"

Player::Player(double const x, double const y, std::string const& filename, double const& theta, std::vector<Game_Object*>& game_objects)
: Mortal{x, y, filename, theta, 3, 1}, stars_left{2}, weapon{}, next_movement{}, won_game{false}
{
    weapon = new Rocket_Launcher{this, "resources/images/rocket_launcher.png"};
    game_objects.push_back(weapon);
    //const std::type_info& old_weapon_type = typeid(*weapon);
}

void Player::handle_collision(Game_Object* game_object)
{
    if((typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Projectile)) && invincibility_frame <= 0)
    {
        hp -= 1;
        invincibility_frame = 1;
    } 
    if (typeid(*game_object) == typeid(Star))
    {
        if (stars_left > 0)
        {
            --stars_left;
        }
        else
        {
            won_game = true;
        }
    }

    if (typeid(*game_object) == typeid(Power_Up) && typeid(*weapon) == typeid(Rocket_Launcher))
    {
        std::cout << "weapon ska bli satt till expired i handle_collition hos player" << std::endl;
        weapon->set_expired();

        /*
        std::cout << "En rocket launcer is expired" << std::endl;
        weapon = new Chainpowerup{this,"resources/images/chainsaw.png"};
        game_objects.push_back(weapon);
        */

    }

}

void Player::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    // Rotation
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        angle -= 100 * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        angle += 100 * t_delta.asSeconds();
    }

    // Movement
    position_vec += get_next_movement(t_delta);
    sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec);

    // Invincibillity
    if (invincibility_frame > 0)
    {
        invincibility_frame -= t_delta.asSeconds();
    }
    
    // Creates something when all stars is collected?
    if (stars_left == 0)
    {
        Star* final_star = new Star{6656, 1536, "resources/images/grand_star.png", 0};
        object_vector.push_back(final_star);
        stars_left = -1;
    } 

     if (weapon && weapon ->is_expired())
    {
        // Assuming you want to delete the old weapon when creating a new one
        //delete weapon; ?????????
        std::cout << "weapon ->is_expired() i update hos player" << std::endl;
    
        if (typeid(*weapon) == typeid(Rocket_Launcher))
        {
            std::cout << "En rocket launcer is expired" << std::endl;
            weapon = new Chainpowerup{this,"resources/images/chainsaw.png"};
            object_vector.push_back(weapon);
        }
        else //if (typeid(*weapon) == typeid(Chainpowerup))
        {
            std::cout << "En chainsaw is expired" << std::endl;
            weapon = new Rocket_Launcher{this, "resources/images/rocket_launcher.png"};
            object_vector.push_back(weapon);
        }
        
        
    }

    //std::cout << "Nu är vi precis innan man kolllar om weapond -> expired" << std::endl;

    /*
    Använda old_weapond type istället?????????!!!!! BLÄÄÄÄÄÄÄÄÄÄÄÄ HAAAATARRRR SEGFAULT!!!!!!!!!!
    if (weapon && weapon->is_expired())
    {
        std::cout << "weapon ->is_expired() i update hos player" << std::endl;
        const std::type_info& old_weapon_type = typeid(*weapon);
        delete weapon;
    
        if (old_weapon_type == typeid(Rocket_Launcher))
        {
            std::cout << "En rocket launcer is expired" << std::endl;
            weapon = new Chainpowerup{this,"resources/images/chainsaw.png"};
            object_vector.push_back(weapon);
        }
        else if (old_weapon_type == typeid(Chainpowerup))
        {
            std::cout << "En chainsaw is expired" << std::endl;
            weapon = new Rocket_Launcher{this, "resources/images/rocket_launcher.png"};
            object_vector.push_back(weapon);
        }
        else
        {
            std::cerr << "Unknown weapon type after deletion" << std::endl;
            // Handle the case when the type is unknown or unexpected
        }
        
        
    }
    */

   /*
   std::cout << "Before checking weapon expiration in Player::update" << std::endl;

    if (weapon && weapon->is_expired())
    {
        std::cout << "Weapon is expired in Player::update" << std::endl;

        const std::type_info& oldWeaponType = typeid(*weapon);

        delete weapon;
        weapon = nullptr;

        if (oldWeaponType == typeid(Rocket_Launcher))
        {
            std::cout << "Creating a Chainpowerup" << std::endl;
            weapon = new Chainpowerup{this, "resources/images/chainsaw.png"};
            object_vector.push_back(weapon);
        }
        else if (oldWeaponType == typeid(Chainpowerup))
        {
            std::cout << "Creating a Rocket Launcher" << std::endl;
            weapon = new Rocket_Launcher{this, "resources/images/rocket_launcher.png"};
            object_vector.push_back(weapon);
        }
        else
        {
            std::cerr << "Unknown weapon type after expiration" << std::endl;
        }
    }

    std::cout << "After checking weapon expiration in Player::update" << std::endl;
    */
    //std::cout << "Nu är vi precis efter man kollar om weapond -> expired" << std::endl;

}

void Player::map_collision(Map& map)
{   
    if( map.has_collided(get_position(), get_radius() ) == true)
    {   
        position_vec -= next_movement;
        sprite.sf::Sprite::setPosition(position_vec);
    }
}

sf::Vector2f Player::get_next_movement(sf::Time const& t_delta)
{   
    int speed{300};
    next_movement.x = 0.f;
    next_movement.y = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))//W
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))//D
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))//A
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))//D
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
    }
    return next_movement;
}

bool Player::has_won() const
{
    return won_game;
}

bool Player::is_dead() const
{
    return hp <= 0;
}

void Player::render_hud(sf::RenderWindow& window)
{
    weapon->render(window);
}