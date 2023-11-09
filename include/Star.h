#include "Static.h"

#if !defined(Star)
#define Star

class Star : Static
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void collision() override;
private:
};

#endif