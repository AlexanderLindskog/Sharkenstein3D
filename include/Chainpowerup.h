#if !defined(CHAINSAWPOWERUP)
#define CHAINSAWPOWERUP

#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include "Data.h"

class Chainpowerup : public Weapon
{
public:
    Chainpowerup(Game_Object* const, Data&);

    void handle_collision(Game_Object*, std::vector<Game_Object*> &) override;
    void update(sf::Time const&,
                     std::vector<Game_Object*>&) override;

    void render(sf::RenderWindow &) override;
    void set_expired() override;

private:
};

#endif