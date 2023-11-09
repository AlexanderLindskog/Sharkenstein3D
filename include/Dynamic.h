#include "Game_Object.h"

#if !defined(Dynamics)
#define Dynamics

class Dynamic
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();

protected:
};


#endif // Dynamic