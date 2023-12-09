#ifndef MORTAL_H
#define MORTAL_H

#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Data.h"

class Mortal : public Dynamic
{
public:
    Mortal(float const, float const, Data const&, Data_desc const&, float const&);
    virtual ~Mortal() = default;

protected:
   int hp;
   double invincibility_frame; 
};

#endif

