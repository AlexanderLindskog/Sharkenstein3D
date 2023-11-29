#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "Static.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include "Data.h"

class Explosion : public Static
{
public:
    Explosion(float const, float const, Data&, Data_desc const&, float const&);
    ~Explosion() = default;

    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    virtual std::string get_type_name() override;
private:
    float time_alive;
    sf::SoundBuffer explosion_buffer;
    sf::Sound explosion_sound;
};

#endif