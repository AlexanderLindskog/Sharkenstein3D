#if !defined(WEAPON)
#define WEAPON

#include <vector>
#include <stack>

#include "Game_Object.h"
#include "Dynamic.h"
#include "Data.h"

class Weapon : public Dynamic
{
public:
    Weapon(Game_Object* const, Data&, float);
    virtual void set_expired() = 0;
    
protected:
    Game_Object* player;
    float weapon_time;
};

#endif