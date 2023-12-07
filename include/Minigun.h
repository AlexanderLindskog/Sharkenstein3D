#if !defined(MINIGUN)
#define MINIGUN

#include <vector>
#include <stack>
#include <memory>

#include "Weapon.h"
#include "Data.h"

class Minigun : public Weapon
{
public:
    Minigun(std::shared_ptr<Game_Object> const&, Data&, Data_desc const&);
    ~Minigun() = default;

    void update(sf::Time const&,
                std::vector<std::shared_ptr<Game_Object>>&) override;
    virtual std::string get_type_name() override;
    void animate(sf::Time const&);
private:
    int ammo;
    sf::IntRect uvRect;
    int blink;
};

#endif