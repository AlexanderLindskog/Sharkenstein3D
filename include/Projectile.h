#include "Dynamic.h"

#if !defined(Projectile)
#define Projectile

class Projectile : public Dynamic
{
public:
    double direction();

    void update(float) override;
    bool collides(Game_Object) override;
    void collision() override;

private:

;}

#endif Projectile