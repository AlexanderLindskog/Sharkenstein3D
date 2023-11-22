#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#ifndef DYNAMIC_H
#define DYNAMIC_H

class Dynamic : public Game_Object
{
public:
    Dynamic(double const, double const, std::string const&, double const&);
    virtual ~Dynamic();

    virtual void update(sf::Time const&, std::vector<Game_Object*> &) = 0;
    //virtual void render(sf::RenderWindow &) = 0;
protected:
    
};

#endif // Dynamic