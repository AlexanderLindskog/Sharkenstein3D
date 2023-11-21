#if !defined(POWER_UP)
#define POWER_UP

#include "Static.h"

class Power_Up : public Static
{
public:
    virtual void handle_collision() = 0;
protected:

};

#endif