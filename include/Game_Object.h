#include <SFML/Graphics.hpp>
#include <string>

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

class Game_Object
{
public:
    Game_Object(double const, double const, std::string const&);
    //~Game_Object();

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;

    virtual void update() = 0;

    //virtual bool collides();
    //virtual void collision();
protected:
    sf::Sprite sprite;
    sf::Texture texture;
    sf::Vector2f position_vec;

    
};

#endif
