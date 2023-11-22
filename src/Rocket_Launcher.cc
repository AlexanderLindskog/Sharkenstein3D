#include <vector>
#include <string>
#include <cmath>

#include "Rocket_Launcher.h"
#include "Weapon.h"
#include "Projectile.h"

Rocket_Launcher::Rocket_Launcher(Game_Object* const player, std::string const& filename)
: Weapon{player, filename, 0.5}
{
    sprite.sf::Sprite::setOrigin(texture.getSize().x / 2 + 10, texture.getSize().y / 2 - 8);
}

void Rocket_Launcher::handle_collision(Game_Object* const)
{}

void Rocket_Launcher::render(sf::RenderWindow & window)
{
    //sf::Vector2f offset {-20, 20};
    //position_vec += offset;
    sprite.setPosition(position_vec); // Behövs??
    sprite.setRotation(angle);
    //sprite.sf::Sprite::setPosition(position_vec + offset);
    window.draw(sprite); // då launcher ska ritas ut på annat ställe....? draw(this); ??
    
}

void Rocket_Launcher::update(sf::Time const& t_delta,
                     std::vector<Game_Object*>& game_objects)
{
    // Update position
    sf::Vector2f offset {};
    offset.x = player->get_radius() * cos(player->get_angle() * M_PI / 180);
    offset.y = player->get_radius() * sin(player->get_angle() * M_PI / 180); //Kompensate for center, the lancher 
    //should be on the players shulder position
    position_vec = player->get_position() + offset;

    angle = player->get_angle();

    if (weapon_time > 0)
    {
        weapon_time -= t_delta.asSeconds();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        offset += position_vec;
        Game_Object* projectile = new Projectile{offset.x, offset.y, "resources/images/missile.png", angle};
        game_objects.push_back(projectile);
        
        weapon_time = 0.5;
    }
}
