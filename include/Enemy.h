#include "Mortal.h"

#if !defined(Enemy)
#define Enemy

class Enemy : public Mortal
{
public:
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void handle_collision();

protected:
    virtual invincibillity() const = 0;
};

#endif