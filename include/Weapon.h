#if !defined(WEAPON)
#define WEAPON

#include <vector>
#include <stack>

#include "Game_Object.h"
#include "Dynamic.h"

class Weapon : public Dynamic
{
public:
    Weapon(Game_Object* const, std::string const&, float);
    //virtual ~Weapon() = default;
    virtual void set_expired() = 0;
    
protected:
    Game_Object* player;
    float weapon_time;
};

#endif