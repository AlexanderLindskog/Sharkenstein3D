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
    Enemy(float const, float const, Data&, Data_desc const&, float const&, std::shared_ptr<Player> const&, Map const &);
    virtual ~Enemy() = default;

    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    virtual void search(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> & object_vector);
    virtual void get_next_movement(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &, sf::Vector2f const, float const); //VARFÖR = 0????
    virtual void set_angle(sf::Vector2f const&);
    virtual void use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector) = 0;
protected:
    std::weak_ptr<Player> player_ptr;
    //std::weak_ptr<Enemy> test_shark_ptr;
    Map map;
    float weapon_cooldown = 1;
    std::vector<sf::Vector2f> ray_dir {};
    std::vector<float> distance_wall {};
    sf::Vector2f plane_vec {};
    std::vector<float> distance_vec {};
    float len(sf::Vector2f const);
    float scalar_prod(sf::Vector2f const,sf::Vector2f const);
};

#endif