#if !defined(RANGE)
#define RANGE

#include "Enemy.h"

class Range : public Enemy
{
public:
    void handle_collision() override;
private:
};

#endif