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

    void update(sf::Time const&,
                     std::vector<std::shared_ptr<Game_Object>>&) override;

    virtual std::string get_type_name() override;
    //virtual void map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> &) override;

private:
};

#endif