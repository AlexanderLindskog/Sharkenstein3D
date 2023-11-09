#include "Dynamic.h"

#if !defined(Weapon)
#define Weapon

class Weapon : public Dynamic
{
public:
    virtual void use() = 0;

    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();
protected:
    float duration;
};

#endif