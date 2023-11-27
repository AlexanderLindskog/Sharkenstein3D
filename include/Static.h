#ifndef STATIC_H
#define STATIC_H

#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"

class Static : public Game_Object
{
public:
    Static(double const, double const, Data&, double const&);
    virtual ~Static() = default;

    virtual void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
protected:
    
};

#endif