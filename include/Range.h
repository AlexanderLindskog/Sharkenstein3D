#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#if !defined(RANGE)
#define RANGE

class Range : public Enemy
{
public:
    Range(double const, double const, std::string const&, double const&);
    virtual ~Range() = default;

    void handle_collision(Game_Object*, std::vector<Game_Object*> &) override;
    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    
private:
};

#endif