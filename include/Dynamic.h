#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Data.h"

#ifndef DYNAMIC_H
#define DYNAMIC_H

class Dynamic : public Game_Object
{
public:
    Dynamic(double const, double const, Data&, double const&);
    virtual ~Dynamic() = default;

protected:
    
};

#endif // Dynamic