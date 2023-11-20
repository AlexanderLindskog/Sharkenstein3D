#if !defined(ROCKET_LAUNCHER)
#define ROCKET_LAUNCHER

#include "Weapon.h"

class Rocket_Launcher : public Weapon
{
public:
    
    void handle_collision(Game_Object*) override;
private:
    float cooldown;
};

#endif