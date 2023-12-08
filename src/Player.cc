#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <sstream>
#include <cmath>
#include <vector>
#include <typeinfo>
#include <memory>
#include "Map.h"
#include "Melee.h"
#include "Star.h"
#include "Player.h"
#include "Boss.h"
#include "Projectile.h"
#include "Rocket_Launcher.h"
#include "Power_Up.h"
#include "Chainpowerup.h"
#include "Chainsaw.h"
#include "Data.h"
#include "Minigun.h"
#include "Minipowerup.h"

Player::Player(float const x, float const y, Data& game_data, Data_desc const& description, float const theta, Map& map)
: Mortal{x, y, game_data, description, theta}, stars_left{},
  angular_velocity{game_data.stats.at(description.data_string).at("angular_velocity")},
  weapon{}, next_movement{}, won_game{false}, map{map}, font {}
{
    if (!font.loadFromFile("resources/GresickMetal-51LXV.otf"))
    {
        std::cout << "Error loading font" << std::endl;
        return;
    }
}

void Player::init_weapon(std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player_shared = shared_from_this();
    
    if (!player_shared)
    {
        throw std::runtime_error("Attempted to use a null shared_ptr.");
    }
    weapon = std::make_shared<Rocket_Launcher>(player_shared, game_data, Data_desc {"rocket_launcher", "rocket_launcher"});
    game_objects.push_back(weapon);
}

void Player::set_stars_left(Data const& game_data)
{
    stars_left = game_data.stars;
}

int Player::get_stars_left()
{
    return stars_left;
}

void Player::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if((typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Boss) || typeid(*game_object) == typeid(Projectile)) && invincibility_frame <= 0)
    {
        hp -= 1;
        invincibility_frame = game_data.stats.at("player").at("invincibility");
    } 
    if (typeid(*game_object) == typeid(Star))
    {
        if (stars_left == 1)
        {
            object_vector.push_back(std::make_shared<Boss>(game_data, Data_desc {"boss", "boss"}, 0, shared_from_this(), map));
        }
        if (stars_left > 0)
        {
            --stars_left;
        }
        else if (stars_left == 0)
        {
            won_game = true;
        }
    }
    if (typeid(*game_object) == typeid(Chainpowerup))
    {
        weapon->set_expired();
        weapon = std::make_shared<Chainsaw>(shared_from_this(), game_data, Data_desc {"chainsaw", "chainsaw"});
        object_vector.push_back(weapon);
    }
    if (typeid(*game_object) == typeid(Minipowerup))
    {
        weapon->set_expired();
        weapon = std::make_shared<Minigun>(shared_from_this(), game_data, Data_desc {"minigun", "minigun"});
        object_vector.push_back(weapon);
    }
}

void Player::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    // Rotation
    float rotation_multiplier {1};
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
    {
        //För att kunna rotera långsammare
        rotation_multiplier = 0.5f;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        angle -= angular_velocity * rotation_multiplier * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        angle += angular_velocity * rotation_multiplier * t_delta.asSeconds();
    }

    // Movement
    get_next_movement(t_delta);

    // Invincibillity
    if (invincibility_frame > 0)
    {
        invincibility_frame -= t_delta.asSeconds();
    }
    
    // Creates something when all stars is collected?

    // Return to default weapon if current is expired
    if (weapon->is_expired())
    {
        weapon = std::make_shared<Rocket_Launcher>(shared_from_this(), game_data, Data_desc {"rocket_launcher", "rocket_launcher"});
        object_vector.push_back(weapon);
    }
}

void Player::set_position(float const x, float const y)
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
    next_movement.x = 0.f;
    next_movement.y = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))//W
    {
        next_movement.x += cos(2 * M_PI * angle / 360 - M_PI_2);
        next_movement.y += sin(2 * M_PI * angle / 360 - M_PI_2);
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

void Player::render_hud(sf::RenderWindow& window, int score, int time)
{
    // Render the weapon sprite 
    weapon->render_hud(window);

    // Give screen red hue when player takes damage
    if(invincibility_frame>0)
    {
        sf::RectangleShape rectangle;
        rectangle.setSize(sf::Vector2f(1280, 720));
        rectangle.setPosition(0, 0);
        rectangle.setFillColor(sf::Color{255,0,0,
                                         invincibility_frame/game_data.stats.at("player").at("invincibility")*255.f});
        window.draw(rectangle);
    }

    // Render the text part of the HUD
    sf::Vector2u window_size = window.getSize();
    /*
    sf::RectangleShape rectangle(sf::Vector2f(0.8*window_size.x, 0.2*window_size.y));
    rectangle.setFillColor(sf::Color(100,250,50));
    rectangle.setPosition(0.1*window_size.x, 0.75*window_size.y);
    window.draw(rectangle);
    */
    sf::Text text {};
    text.setFont(font);
    text.setFillColor(sf::Color::White);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(2);
    std::stringstream ss;
    ss << "HP: " << get_hp(); 
    text.setString(ss.str());
    text.setCharacterSize(window_size.y / 6);
    text.setPosition(window_size.x*0.05, window_size.y *0.95 - 1.5*text.getLocalBounds().height);
    window.draw(text);
    
    ss.str("");
    ss << "Score: " << score;
    text.setString(ss.str());
    text.setPosition(0.95*window_size.x - text.getLocalBounds().width, 0.95*window_size.y - 1.5*text.getLocalBounds().height);
    window.draw(text);

    ss.str("");
    int minutes {};
    int seconds {};
    std::string minutes_string {"00"};
    std::string seconds_string {"00"};
    std::string milliseconds_string {"00"};
    if (time > (1000*60))
    {
        minutes = time / (1000*60);
        time -= (minutes*1000*60);
        if (minutes < 10)
        {
            minutes_string = "0" + std::to_string(minutes);
        }
        else
        {
            minutes_string = std::to_string(minutes);
        }
    }
    if (time > 1000)
    {
        seconds = time / 1000;
        time -= seconds * 1000; 
        if (seconds < 10)
        {
            seconds_string = "0" + std::to_string(seconds);
        }
        else
        {
            seconds_string = std::to_string(seconds);
        }
    }
    if (time < 10)
    {
        milliseconds_string = "00" + std::to_string(time);
    }
    else if (time < 100)
    {
        milliseconds_string = "0" + std::to_string(time);
    }
    else
    {
        milliseconds_string = std::to_string(time);
    }
    ss << "Time: " << minutes_string << ":" << seconds_string << ":" << milliseconds_string;
    text.setString(ss.str());
    text.setCharacterSize(window_size.x/ 20);
    text.setPosition(0.7*window_size.x, 0);
    window.draw(text);

}

int Player::get_hp()
{
    return hp;
}

std::string Player::get_type_name() 
{
    return "player";
}
