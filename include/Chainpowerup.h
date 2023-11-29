#if !defined(CHAINSAWPOWERUP)
#define CHAINSAWPOWERUP

#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include "Data.h"

class Chainpowerup : public Weapon
{
public:
    Chainpowerup(std::shared_ptr<Game_Object> const&, Data&, Data_desc const&);

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void update(sf::Time const&,
                     std::vector<std::shared_ptr<Game_Object>>&) override;

    void render(sf::RenderWindow &) override;
    void set_expired() override;
    virtual std::string get_type_name() override;

private:
};

#endif