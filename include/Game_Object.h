#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>

#include "Map.h"

class Game_Object
{
public:
    Game_Object(double const, double const, std::string const&, double const&);
    virtual ~Game_Object() = default;

    virtual double get_angle();
    virtual sf::Vector2f get_position();
    virtual bool has_collided(Game_Object* const) const;
    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &);
    virtual void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) = 0;
    virtual void render(sf::RenderWindow &);
    virtual double get_radius();
    virtual bool is_expired() const;
    virtual void map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> &);

protected:
    sf::Sprite sprite;
    sf::Texture texture;
    sf::Vector2f position_vec;
    float angle;
    float radius;
    bool expired;
};

#endif
