#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Map.h"
#include <string>
#include <vector>

#if !defined(RANGE)
#define RANGE

class Range : public Enemy
{
public:
    Range(double const, double const, std::string const&, double const&, Player*, Map const&);
    //virtual ~Range() = default;

    void handle_collision(Game_Object*) override;
    void update(sf::Time const&, std::vector<Game_Object*> &) override;
    void set_angle(sf::Vector2f const&);
    void use_weapon(std::vector<Game_Object*> & object_vector);
    bool n_terms(int const) override;
    void get_next_movement(sf::Time const&, std::vector<Game_Object*> &, sf::Vector2f const, float const, int const) override;
    
private:
    double weapon_cooldown {1};
};

#endif