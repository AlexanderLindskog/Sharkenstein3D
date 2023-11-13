#ifndef GAME_OBJECT_TEST_H
#define GAME_OBJECT_TEST_H

#include <SFML/Graphics.hpp>
#include <string>


class Game_Object_test
{
public:
    Game_Object_test(double const, double const, std::string const&);
    //~Game_Object_test();

    virtual sf::Sprite get_sprite() = 0;
    virtual sf::Texture get_texture() = 0;

    virtual void update() = 0;

    //virtual bool collides();
    //virtual void collision();
protected:
    sf::Sprite sprite;
    sf::Texture texture;
    sf::Vector2f position_vec;

    //double x_pos;
    //double y_pos;
    
};

#endif