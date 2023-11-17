#include "Power_Up.h"

#if !defined(Chainpowerup)
#define Chainpowerup

class Chainpowerup : public Power_up
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void handle_collision() override;
private:
};

#endif