#ifndef MORTAL_H
#define MORTAL_H

#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Mortal : public Dynamic
{
public:
    Mortal(float const, float const, std::string const&, float const&, int, float);
    virtual ~Mortal() = default;

protected:
   int hp;
   double invincibility_frame; 
};

#endif

