#ifndef STATIC_H
#define STATIC_H

#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>

class Static : public Game_Object
{
public:
    Static(double const, double const, std::string const&, double const&);
    virtual ~Static() = default;

    virtual void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
protected:
    
};

#endif