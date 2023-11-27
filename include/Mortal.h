#ifndef MORTAL_H
#define MORTAL_H

#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Mortal : public Dynamic
{
public:
    Mortal(double const, double const, std::string const&, double const&, int, double);
    virtual ~Mortal() = default;

protected:
   int hp;
   double invincibility_frame; 
};

#endif

