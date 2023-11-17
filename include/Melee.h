#if !defined(MELEE)
#define MELEE

#include "Enemy.h"

class Melee : public Enemy
{
public:
    void handle_collision() override;
private:
};

#endif