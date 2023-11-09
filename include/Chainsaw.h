#include "Weapon.h"

#if !defined(Chainsaw)
#define Chainsaw

class Chainsaw : public Weapon
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void collision() override;

    void use() overrride;
private:

};

#endif