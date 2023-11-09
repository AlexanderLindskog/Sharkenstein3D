#include "Game_Object.h"

#if !defined(Static)
#define Static

class Static : public Game_Object
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();
protected:

};

#endif