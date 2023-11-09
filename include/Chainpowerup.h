#include "Power_up.h"

#if !defined(Chainpowerup)
#define Chainpowerup

class Chainpowerup : public Power_up
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void collision() override;
private:
};

#endif