#if !defined(WEAPON)
#define WEAPON

#include <vector>
#include <stack>
#include <memory>

#include "Game_Object.h"
#include "Dynamic.h"
#include "Data.h"

class Weapon : public Dynamic
{
public:
    Weapon(std::shared_ptr<Game_Object> const&, Data&, Data_desc const&, float);
    virtual ~Weapon() = default;
    virtual void set_expired() = 0;
    
protected:
    std::weak_ptr<Game_Object> player_ptr;
    float weapon_time;
};

#endif