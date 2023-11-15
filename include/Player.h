#include <SFML/Graphics.hpp>
#include "Mortal.h"
#include <string>

#ifndef PLAYER_H
#define PLAYER_H

class Player : public Mortal
{
public:
    Player(double const, double const, std::string const&);

    void process_event(sf::Keyboard::Key key, bool checkPressed);
    void update() override;
    sf::Vector2f get_position() override;
    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;
    //bool collides(Game_Object) override;
    //void collision() override;
private:
    bool up;
    bool down;
    bool left;
    bool right;    
};

#endif