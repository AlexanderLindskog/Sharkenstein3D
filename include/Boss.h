#include "Enemy.h"

#if !defined(Boss)
#define Boss

class Boss : public Enemy
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void handle_collision() override;

private:
    float invincibillity() override;
};

#endif