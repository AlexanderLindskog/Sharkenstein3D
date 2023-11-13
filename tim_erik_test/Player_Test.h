#include <SFML/Graphics.hpp>
#include "Game_Object_test.h"
#include <string>

#ifndef PLAYER_TEST_H
#define PLAYER_TEST_H

class Player_Test : public Game_Object_test
{
public:
    Player_Test(double const, double const, std::string const&);

    void process_event(sf::Keyboard::Key key, bool checkPressed);
    void update() override;
    sf::Vector2f get_position();
    sf::Sprite get_sprite() override;
    sf::Texture get_texture() override;
    //bool collides(Game_Object) override;
    //void collision() override;
private:
    bool up;
    bool down;
    bool left;
    bool right;

    //sf::Sprite sprite;
    //sf::Texture texture;

    //double x_pos;
    //double y_pos;
    
};

#endif