#if !defined(CHAINSAW)
#define CHAINSAW

#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include "Data.h"

class Chainsaw : public Weapon
{
public:
    Chainsaw(std::shared_ptr<Game_Object> const&, Data&, Data_desc const&);

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void update(sf::Time const&,
                     std::vector<std::shared_ptr<Game_Object>>&) override;

    virtual std::string get_type_name() override;

    void animate(sf::Time const&);
private:
    sf::IntRect uvRect;
    int blink;
};

#endif