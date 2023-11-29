#include "Explosion.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>
#include "Data.h"

Explosion::Explosion(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta)
: Static{x, y, game_data, description, theta}, time_alive{0.f}, explosion_buffer{}, explosion_sound{}
{
    if (!explosion_buffer.loadFromFile("resources/explosion2.ogg"))
    {
        throw std::logic_error("Could not load exlposion.ogg");
    }
    explosion_sound.setBuffer(explosion_buffer);
    explosion_sound.play();
}

void Explosion::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    time_alive += t_delta.asSeconds();

    if(time_alive > 0.5)
    {
        expired = true;
    }
}

std::string Explosion::get_type_name() 
{
    return "explosion";
}