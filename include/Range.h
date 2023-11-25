#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Map.h"
#include <string>
#include <vector>
#include "Data.h"

#if !defined(RANGE)
#define RANGE

class Range : public Enemy
{
public:
    Range(double const, double const, Data&, double const&, Player*, Map const&);
    //virtual ~Range() = default;

    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    bool n_terms(int const) override;
    void get_next_movement(sf::Time const&, std::vector<Game_Object*> &, sf::Vector2f const, float const, int const) override;
    void use_weapon(std::vector<Game_Object*> & object_vector) override;
private:
    
};

#endif