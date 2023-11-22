#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Map.h"
#include <cmath>
#include <vector>
#include <string>

Enemy::Enemy(double const x, double const y, std::string const& filename,double const& theta,
             int init_hp, double invincibility, Player* p_ptr, Map const& map)
: Mortal{x, y, filename, theta, init_hp, invincibility}, player_ptr{p_ptr}, map{map}
{}


