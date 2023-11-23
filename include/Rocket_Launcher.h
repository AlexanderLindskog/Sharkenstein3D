#if !defined(ROCKET_LAUNCHER)
#define ROCKET_LAUNCHER

#include <vector>
#include <stack>

#include "Weapon.h"

class Rocket_Launcher : public Weapon
{
public:
    Rocket_Launcher(Game_Object* const, std::string const&);
    //virtual ~Rocket_Launcher() = default;

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&,
                std::vector<Game_Object*>&) override;
                
    void render(sf::RenderWindow &) override;
    void set_expired() override;

protected:
};

#endif