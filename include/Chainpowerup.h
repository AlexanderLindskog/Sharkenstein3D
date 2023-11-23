#if !defined(CHAINSAWPOWERUP)
#define CHAINSAWPOWERUP

#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Chainpowerup : public Weapon
{
public:
    Chainpowerup(Game_Object* const, std::string const&);
    //virtual ~Chainpowerup();

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&,
                     std::vector<Game_Object*>&) override;

    void render(sf::RenderWindow &) override;
    void set_expired() override;

private:
};

#endif