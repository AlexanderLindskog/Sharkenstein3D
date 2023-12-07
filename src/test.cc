#include "catch.hpp"

#include <fstream>
#include <sstream>
#include "Enemy.h"
#include "Map.h"
#include "Data.h"
#include "Melee.h"
#include "Star.h"

TEST_CASE("Kollision med spelare och enemy")
{
    Data game_data {};
    
    game_data.textures["no_texture"].loadFromFile("resources/images/no_texture.png");

    std::ifstream input_file {"resources/data/stats.csv"};
    std::string line {};
    std::vector<std::string> stat_names {};

    if (!input_file.is_open())
    {
        throw(std::runtime_error("Error opening file."));
    }

    // Read stat_names
    std::getline(input_file, line);
    std::istringstream stat_names_iss {line};
    std::string stat_name {};
    std::getline(stat_names_iss, stat_name, ',');  // throw 0,0 because it is not a name of a stat
    while (std::getline(stat_names_iss, stat_name, ','))
    {
        stat_names.push_back(stat_name);
    }

    // Read stats
    while (std::getline(input_file, line))
    {
        std::istringstream row {line};
        std::string cell {};
        std::string class_name {};
        float value {};
        
        std::getline(row, class_name, ',');  // Get class name in first cell
        
        for (auto& stat_name : stat_names)  // Get stats
        {
            std::getline(row, cell, ',');
            std::istringstream cell_iss {cell};
            cell_iss >> value;
            game_data.stats[class_name][stat_name] = value;
        }
    }




    Map map {game_data.textures};
    std::vector<std::shared_ptr<Game_Object>> game_objects {};

    std::shared_ptr<Player> player = std::make_shared<Player>(0, 0, game_data, Data_desc {"no_texture", "player"}, 0, map);
    game_objects.push_back(player);
    player->init_weapon(game_objects);
    CHECK(player->get_hp() == game_data.stats["player"]["hp"]);
    std::shared_ptr<Melee> melee = std::make_shared<Melee>(0, 0, game_data, Data_desc {"no_texture", "melee"}, 0, player, map);
    game_objects.push_back(melee);

    CHECK(player->has_collided(melee.get()));
    player->update(sf::seconds(game_data.stats["player"]["invincibllity"] + 1.0f), game_objects);
    player->handle_collision(melee.get(),game_objects);

    CHECK(player->get_hp() == game_data.stats["player"]["hp"] - 1); //One less than previosly

    std::shared_ptr<Star> star = std::make_shared<Star>(0, 0, game_data, Data_desc {"no_texture", "star"}, 0);
    game_objects.push_back(star);
    game_data.stars = 2;
    player->set_stars_left(game_data);
    //player->update(sf::seconds(game_data.stats["player"]["invincibllity"] + 1.0f), game_objects);
    player->handle_collision(star.get(),game_objects);
    CHECK(player->get_stars_left() == game_data.stars - 1);



}