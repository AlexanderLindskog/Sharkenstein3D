#ifndef STATIC_H
#define STATIC_H

#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>

class Static : public Game_Object
{
public:
    Static(float const, float const, std::string const&, float const&);
    virtual ~Static() = default;

    virtual void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
protected:
    
};

#endif