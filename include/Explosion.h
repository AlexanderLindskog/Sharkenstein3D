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
    Explosion(double const, double const, Data&, double const&);
    ~Explosion() = default;

    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
private:
    float time_alive{0.f};
    sf::SoundBuffer explosion_buffer;
    sf::Sound explosion_sound;

};

#endif