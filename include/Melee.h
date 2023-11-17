#include "Enemy.h"

#if !defined(Melee)
#define Melee

class Melee : public Enemy
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void handle_collision() override;
private:
    float invincibillity() override;
};

#endif