#if !defined(CHAINSAWPOWERUP)
#define CHAINSAWPOWERUP

#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Chainpowerup : public Weapon
{
public:
    Chainpowerup(std::shared_ptr<Game_Object> const&, std::string const&);

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void update(sf::Time const&,
                     std::vector<std::shared_ptr<Game_Object>>&) override;

    void render(sf::RenderWindow &) override;
    void set_expired() override;

private:
};

#endif