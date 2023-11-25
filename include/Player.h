#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "Mortal.h"
#include "Weapon.h"

class Player : public Mortal
{
public:
    Player(double const, double const, std::string const&, double const&, std::vector<std::shared_ptr<Game_Object>> &);

    void update(sf::Time const&, std::vector<std::shared_ptr<Game_Object>> &) override;
    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    void map_collision(Map& map, std::vector<std::shared_ptr<Game_Object>> & game_objects) override;
    void get_next_movement(sf::Time const&);
    bool has_won() const;
    bool is_dead() const;
    void set_position(double const, double const);
    void render_hud(sf::RenderWindow&);
    int get_hp();
protected:
    int stars_left;
    Weapon* weapon;
    sf::Vector2f next_movement;
    bool won_game;
};

#endif