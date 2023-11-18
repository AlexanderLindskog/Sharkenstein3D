#if !defined(ENEMY)
#define ENEMY

#include "Mortal.h"

class Enemy : public Mortal
{
public:
    virtual void handle_collision() override;
protected:
};

#endif