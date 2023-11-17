#if !defined(CHAINSAWPOWERUP)
#define CHAINSAWPOWERUP

#include "Power_Up.h"

class Chainpowerup : public Power_Up
{
public:
    void handle_collision() override;
private:
};

#endif