#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "Static.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>

class Explosion : public Static
{
public:
    Explosion(double const, double const, std::string const&, double const&);
    ~Explosion() = default;

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&, std::vector<Game_Object*> &) override;
private:
    float time_alive{0.f};
    sf::SoundBuffer explosion_buffer;
    sf::Sound explosion_sound;

};

#endif