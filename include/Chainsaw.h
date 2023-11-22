#if !defined(CHAINSAW)
#define CHAINSAW

#include <vector>
#include <string>

#include "Weapon.h"

class Chainsaw : public Weapon
{
public:
    Chainsaw(Game_Object*, std::string const&);

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&,
                std::vector<Game_Object*>&) override;
    void use(Game_Object* const, std::vector<Game_Object*>&) override;
protected:
    float duration;
};

#endif