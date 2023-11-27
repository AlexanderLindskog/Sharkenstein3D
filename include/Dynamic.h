#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#ifndef DYNAMIC_H
#define DYNAMIC_H

class Dynamic : public Game_Object
{
public:
    Dynamic(float const, float const, std::string const&, float const&);
    virtual ~Dynamic() = default;

protected:
    
};

#endif // Dynamic