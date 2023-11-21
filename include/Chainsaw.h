#if !defined(CHAINSAW)
#define CHAINSAW

#include "Weapon.h"

class Chainsaw : public Weapon
{
public:
    void handle_collision() override;
private:

};

#endif