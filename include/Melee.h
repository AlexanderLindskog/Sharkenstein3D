#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#if !defined(MELEE)
#define MELEE

class Melee : public Enemy
{
public:
    Melee(double const, double const, std::string const&, double const&);
    virtual ~Melee() = default;

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    
private:
};

#endif