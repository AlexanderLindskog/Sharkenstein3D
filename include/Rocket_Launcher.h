#if !defined(ROCKET_LAUNCHER)
#define ROCKET_LAUNCHER

#include <vector>
#include <stack>
#include <memory>

#include "Weapon.h"

class Rocket_Launcher : public Weapon
{
public:
    Rocket_Launcher(std::shared_ptr<Game_Object> const&, std::string const&);
    ~Rocket_Launcher() = default;

    void update(sf::Time const&,
                std::vector<std::shared_ptr<Game_Object>>&) override;
    void set_expired() override;

protected:
};

#endif