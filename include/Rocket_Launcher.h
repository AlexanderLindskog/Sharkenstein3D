#if !defined(ROCKET_LAUNCHER)
#define ROCKET_LAUNCHER

#include <vector>
#include <stack>

#include "Weapon.h"
#include "Data.h"

class Rocket_Launcher : public Weapon
{
public:
    Rocket_Launcher(Game_Object* const, Data&);

    void update(sf::Time const&,
                std::vector<Game_Object*>&) override;
    void set_expired() override;

protected:
};

#endif