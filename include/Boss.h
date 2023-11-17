#if !defined(BOSS)
#define BOSS

#include "Enemy.h"

class Boss : public Enemy
{
public:
    void handle_collision() override;
private:
};

#endif