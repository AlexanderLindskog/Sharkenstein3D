#include "Dynamic.h"

#if !defined(Mortal)
#define Mortal

class Mortal : public Dynamic
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();

protected:
    int hp;
    virtual float invincibillity() = 0;
};

#endif

