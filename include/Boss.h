#if !defined(BOSS)
#define BOSS

#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Map.h"
#include "Player.h"
#include "Data.h"

class Boss : public Enemy
{
public:
    Boss(Data&, Data_desc const&, float const&, std::shared_ptr<Player> const&, Map const&);
    ~Boss() = default;
    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    bool n_terms(int const) override;
    void get_next_movement(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &, sf::Vector2f const, float const, int const) override;
    void use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector) override;
    virtual std::string get_type_name() override;
private:
    float speed;
};

#endif