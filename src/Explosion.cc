#include "Explosion.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>

Explosion::Explosion(double const x, double const y, std::string const& filename, double const& theta)
: Static{x, y, filename, theta}
{
    if (!explosion_buffer.loadFromFile("resources/explosion2.ogg"))
    {
        throw std::logic_error("Could not load exlposion.ogg");
    }
    explosion_sound.setBuffer(explosion_buffer);
    explosion_sound.play();
}

void Explosion::handle_collision(Game_Object* game_object)
{
        
}

void Explosion::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    time_alive += t_delta.asSeconds();

    if(time_alive > 0.5)
    {
        expired = true;
    }
}