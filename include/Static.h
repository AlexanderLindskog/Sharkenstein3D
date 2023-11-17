#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>

#ifndef STATIC_H
#define STATIC_H

class Static : public Game_Object
{
public:
    Static(double const, double const, std::string const&, double const&);

    virtual void update(sf::Time const&, std::vector<Game_Object*> &) = 0;
    virtual void handle_collision(Game_Object* &) = 0;
protected:
    
};

#endif