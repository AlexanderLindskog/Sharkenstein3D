#if !defined(WEAPON)
#define WEAPON

#include "Dynamic.h"

class Weapon : public Dynamic
{
public:
    virtual void use() = 0;
protected:
    float duration;
};

#endif