#if !defined(ENEMY)
#define ENEMY

#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Enemy : public Mortal
{
public:
    Enemy(double const, double const, std::string const&, double const&);
    virtual ~Enemy() = default;

    virtual void update(sf::Time const&, std::vector<Game_Object*> &) override;
    virtual void handle_collision(Game_Object*) = 0;
private:
};

#endif