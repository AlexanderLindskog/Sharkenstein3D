#include "static.h"
#if !defined(Power_up)
#define Power_up

class Power_up : public Static
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();
protected:

};

#endif