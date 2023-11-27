#if !defined(ENEMY)
#define ENEMY

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Mortal.h"
#include "Player.h"
#include "Map.h"
#include "Data.h"


class Enemy : public Mortal
{
public:
    Enemy(double const, double const, Data&, double const&, int, double, std::shared_ptr<Player> const&, Map const &);
    virtual ~Enemy() = default;

    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    virtual void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) = 0;
    virtual int search(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> & object_vector);
    virtual bool n_terms(int const) = 0;
    virtual void get_next_movement(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &, sf::Vector2f const, float const, int const) = 0;
    virtual void set_angle(sf::Vector2f const&);
    virtual void use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector) = 0;
protected:
    std::weak_ptr<Player> player_ptr;
    Map map;
    double weapon_cooldown = 1;
};

#endif