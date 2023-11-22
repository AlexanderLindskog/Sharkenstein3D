#if !defined(ENEMY)
#define ENEMY

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Mortal.h"
#include "Player.h"
#include "Map.h"


class Enemy : public Mortal
{
public:
    Enemy(double const, double const, std::string const&, double const&, int, double, Player*, Map const &);
    //virtual ~Enemy() = default;

    virtual void handle_collision(Game_Object*) = 0;
    virtual void update(sf::Time const&, std::vector<Game_Object*> &) = 0;
    
protected:
    Player* player_ptr;
    Map map;
};

#endif