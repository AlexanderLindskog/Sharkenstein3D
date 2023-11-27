#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>
#include <typeinfo>
#include <memory>

#include "Melee.h"
#include "Star.h"
#include "Player.h"
#include "Boss.h"
#include "Projectile.h"
#include "Rocket_Launcher.h"
#include "Power_Up.h"
#include "Chainpowerup.h"
#include "Data.h"

Player::Player(double const x, double const y, Data& game_data, double const theta)
: Mortal{x, y, game_data, theta, 3, 1}, stars_left{6}, weapon{}, next_movement{}, won_game{false}
{}

void Player::init_weapon(std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player_shared = shared_from_this();
    
    if (!player_shared)
    {
        throw std::runtime_error("Attempted to use a null shared_ptr.");
    }
    set_up_sprite(game_data.textures["player"]);
    weapon = std::make_shared<Rocket_Launcher>(player_shared, game_data);
    game_objects.push_back(weapon);
}

void Player::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if((typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Boss) || typeid(*game_object) == typeid(Projectile)) && invincibility_frame <= 0)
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
    if (typeid(*game_object) == typeid(Power_Up))
    {
        weapon->set_expired();
<<<<<<< HEAD
        weapon = new Chainpowerup{this, game_data};
=======
        weapon = std::make_shared<Chainpowerup>(shared_from_this(), "resources/images/chainsaw.png");
>>>>>>> develop
        object_vector.push_back(weapon);
    }
}

void Player::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    // Rotation
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        angle -= 300 * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        angle += 300 * t_delta.asSeconds();
    }

    // Movement
    get_next_movement(t_delta);

    // Invincibillity
    if (invincibility_frame > 0)
    {
        invincibility_frame -= t_delta.asSeconds();
    }
    
    // Creates something when all stars is collected?
    if (stars_left == 0)
    {
<<<<<<< HEAD
        Star* final_star = new Star{6656, 1536, game_data, 0};
        object_vector.push_back(final_star);
=======
        object_vector.push_back(std::make_shared<Star>(6656, 1536, "resources/images/grand_star.png", 0));
>>>>>>> develop
        stars_left = -1;
    } 

    // Return to default weapon if current is expired
<<<<<<< HEAD
    if (weapon == nullptr || weapon->is_expired())
    {   
        std::cout << "nytt vapen" << std::endl;
        weapon = new Rocket_Launcher{this, game_data};
=======
    if (weapon->is_expired())
    {
        weapon = std::make_shared<Rocket_Launcher>(shared_from_this(), "resources/images/rocket_launcher.png");
>>>>>>> develop
        object_vector.push_back(weapon);
    }
}

void Player::set_position(double const x, double const y)
{
    position_vec.x = x;
    position_vec.y = y;
}

void Player::map_collision(Map& map,std::vector<std::shared_ptr<Game_Object>> & game_objects)
{   
    
    if( map.has_collided(position_vec.x + next_movement.x, position_vec.y + next_movement.y, get_radius() ) == false)
    {   
        position_vec += next_movement;
        sprite.sf::Sprite::setPosition(position_vec);
    }
    else if( map.has_collided(position_vec.x + next_movement.x, position_vec.y, get_radius() ) == false)
    {   
        position_vec.x += next_movement.x;
        sprite.sf::Sprite::setPosition(position_vec);
    }
    else if( map.has_collided(position_vec.x, position_vec.y + next_movement.y, get_radius() ) == false)
    {   
        position_vec.y += next_movement.y;
        sprite.sf::Sprite::setPosition(position_vec);
    }

}

void Player::get_next_movement(sf::Time const& t_delta)
{   
    int speed{300};
    next_movement.x = 0.f;
    next_movement.y = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))//W
    {
        next_movement.x += cos(2 * M_PI * angle / 360 - M_PI_2);
        next_movement.y += sin(2 * M_PI * angle / 360 - M_PI_2);
        //std::cout << next_movement.x << ' ' << next_movement.y << ' ' << t_delta.asMilliseconds() << std::endl;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))//D
    {
        next_movement.x += cos(2 * M_PI * angle / 360 + M_PI_2);
        next_movement.y += sin(2 * M_PI * angle / 360 + M_PI_2);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))//A
    {
        next_movement.x += cos(2 * M_PI * angle / 360  + M_PI);
        next_movement.y += sin(2 * M_PI * angle / 360  + M_PI);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))//D
    {
        next_movement.x += cos(2 * M_PI * angle / 360);
        next_movement.y += sin(2 * M_PI * angle / 360);
    }
    
    if (next_movement.x < 0.000001 && next_movement.x > -0.000001)
    {
        next_movement.x = 0;
    }
    if (next_movement.y < 0.000001 && next_movement.y > -0.000001)
    {
        next_movement.y = 0;
    }
    
    if (next_movement.x != 0.f && next_movement.y != 0.f)
    {
        next_movement.x = next_movement.x / sqrt(pow(next_movement.x, 2) + pow(next_movement.y, 2));
        next_movement.y = next_movement.y / sqrt(pow(next_movement.x, 2) + pow(next_movement.y, 2));
    }
    next_movement.x *= speed * t_delta.asSeconds();
    next_movement.y *= speed * t_delta.asSeconds();
    return;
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

int Player::get_hp()
{
    return hp;
}