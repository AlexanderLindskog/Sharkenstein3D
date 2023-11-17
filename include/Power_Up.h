#include "Static.h"
#if !defined(Power_up)
#define Power_up

class Power_up : public Static
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void handle_collision();
protected:

};

#endif