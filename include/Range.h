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
    Range(float const, float const, Data&, Data_desc const&, float const&, std::shared_ptr<Player> const&, Map const&);
    ~Range() = default;

    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    bool n_terms(int const) override;
    void get_next_movement(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &, sf::Vector2f const, float const, int const) override;
    void use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector) override;
    virtual std::string get_type_name() override;
private:
    
};

#endif