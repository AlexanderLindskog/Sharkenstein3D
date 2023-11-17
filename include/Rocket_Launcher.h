#include "Weapon.h"

#if !defined(Rocket_launcher)
#define Rocket_Launcher

class Rocket_Launcher : public Weapon
{
public:
    void use() overrride;
    
    void update(float) override;
    bool collides(Game_Object) override;
    void handle_collision() override;
private:
    float cooldown();
};

#endif