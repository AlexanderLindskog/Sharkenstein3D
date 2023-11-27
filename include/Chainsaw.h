#if !defined(CHAINSAW)
#define CHAINSAW

#include <vector>
#include <string>

#include "Weapon.h"
#include "Data.h"

class Chainsaw : public Weapon
{
public:
    Chainsaw(Game_Object*, Data&);

    void handle_collision(Game_Object*, std::vector<Game_Object*> &) override;
    void update(sf::Time const&,
                std::vector<Game_Object*>&) override;
protected:
    float duration;
};

#endif