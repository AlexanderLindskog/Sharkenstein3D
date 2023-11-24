#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#if !defined(BOSS)
#define BOSS

class Boss : public Enemy
{
public:
    Boss(double const, double const, std::string const&, double const&);
    //virtual ~Boss() = default;

    void handle_collision(Game_Object*, std::vector<Game_Object*> &) override;
    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    
private:
};

#endif