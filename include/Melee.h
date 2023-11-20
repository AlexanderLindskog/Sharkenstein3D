#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#if !defined(MELEE)
#define MELEE

#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>

class Melee : public Enemy
{
public:
    Melee(double const, double const, std::string const&, double const&);
    virtual ~Melee() = default;

    void handle_collision(Game_Object*) override;
    using Enemy::update;
private:
};

#endif