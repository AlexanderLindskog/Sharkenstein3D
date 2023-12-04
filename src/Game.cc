#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <typeinfo>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>

#include "Game_Object.h"
#include "Star.h"
#include "Player.h"
#include "Projectile.h"
#include "Static.h"
#include "Dynamic.h"
#include "Mortal.h"
#include "Map.h"
#include "State.h"
#include "Game.h"
#include "Map.h"
#include "Enemy.h"
#include "Melee.h"
#include "Hajscore.h"
#include "New_hajscore.h"
#include "Power_Up.h"
#include "Chainpowerup.h"
#include "Range.h"
#include "Boss.h"
#include "Data.h"
#include "Game_Over.h"
#include "Hud.h"
#include <typeinfo>


unsigned const screenw {1280};
unsigned const screenh {720};

Game::Game()
: State{"atdoomsgate.ogg"}, game_data{}, map{game_data.textures}, player{}, game_objects{},
  view{sf::Vector2f(100.f,100.f),sf::Vector2f(screenw,screenh)}, 
  score{}, clock{}
{   
    load_textures();
    load_stats();
    load_sounds();
    view.zoom(2.f);

    // en ruta 64*4 = 256
    //Skapar en spelare, sätter position senare
    player = std::make_shared<Player>(0, 0, game_data, Data_desc {"player", "player"}, 0, map);
    game_objects.push_back(player);
    player->init_weapon(game_objects);

    //test_shark = std::make_shared<Melee>(0, 0, game_data, Data_desc {"melee", "melee"}, 0, player, map);
    //game_objects.push_back(test_shark);
    

    // Spawn Game_Objects from Map
    for (auto const& map_tile : map.map_tiles)
    {   
        float current_x {((map_tile -> x) + 0.5f)*4*64};
        float current_y {((map_tile -> y) + 0.5f)*4*64};

        switch (map_tile -> description)
        {
        case 'S':  // Star
            game_objects.push_back(std::make_shared<Star>(current_x, current_y, game_data, Data_desc {"star", "star"}, 0));
            ++game_data.stars;
            map_tile -> description = ' ';
            break;
        case 'M':  // Melee
            game_objects.push_back(std::make_shared<Melee>(current_x, current_y, game_data, Data_desc {"melee", "melee"}, 0, player, map));
            map_tile -> description = ' ';
            break;
        case 'R':  // Range
            game_objects.push_back(std::make_shared<Range>(current_x, current_y, game_data, Data_desc {"range", "range"}, 0, player, map));
            map_tile -> description = ' ';
            break;
        case 'P':  // Player
            player->set_position(current_x, current_y);
            map_tile -> description = ' ';
            break;
        case 'C': // Chainpowerup
            game_objects.push_back(std::make_shared<Chainpowerup>(current_x, current_y, game_data, Data_desc {"chainpowerup", "chainpowerup"}, 0));
            map_tile -> description = ' ';
            break;
        case 'B':  // Boss
            game_data.boss_spawn = sf::Vector2f(current_x, current_y);
            map_tile -> description = ' ';
            break;
        default:
            if (isdigit(map_tile->description))
            {
                int door_number {std::stoi(std::string(1, map_tile->description))}; 
                game_data.doors[door_number].push_back(sf::Vector2i(map_tile->x, map_tile->y));
            }   
            break;
        }
    }
    player->set_stars_left(game_data);

    map.build_texture();
}

void Game::handle(sf::Event const& event)
{

}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    std::vector<std::shared_ptr<Game_Object>> new_game_objects {};

    //FPS-counter
    //std::cout << 1 / t_delta.asSeconds() << std::endl;

    // Check and handle collisions
    for (unsigned i { 0 }; i < game_objects.size(); ++i)
    {
        for (unsigned j { i + 1 }; j < game_objects.size(); ++j)
        {
            if (game_objects.at(i)->has_collided(game_objects.at(j).get()))
            {
                game_objects.at(i)->handle_collision(game_objects.at(j).get(), new_game_objects);
                game_objects.at(j)->handle_collision(game_objects.at(i).get(), new_game_objects);
            }
        }
    }
   
    // Update time related and create new objects
    for (auto game_object : game_objects)
    {
        game_object->update(t_delta, new_game_objects);
    }

    // Check and handle collision with walls
    for (auto game_object : game_objects)
    {
        game_object->map_collision(map, new_game_objects);
    }

    // Delete game objects
    for (unsigned i { 0 }; i < game_objects.size();)
    {
        if (game_objects.at(i)->is_expired())
        { 
            if (typeid(*game_objects.at(i)) == typeid(Melee))
            {
                score += 100.0;
            }
            else if (typeid(*game_objects.at(i)) == typeid(Range))
            {
                score += 200.0;
            }
            else if (typeid(*game_objects.at(i)) == typeid(Boss))
            {
                score += 500.0;
            }
            else if (typeid(*game_objects.at(i)) == typeid(Star))
            {
                auto unlock_doors = game_data.doors.find(game_data.stars - player->get_stars_left());
                
                if (unlock_doors != game_data.doors.end())
                {
                    for (auto const& unlock_door : unlock_doors->second)
                    {
                        int map_tile_nr {unlock_door.x + unlock_door.y * map.col_nr};
                        map.map_tiles.at(map_tile_nr) = std::make_shared<Map_Tile>(unlock_door.x, unlock_door.y, ' ', game_data.textures);
                        map.build_texture();
                    }
                }
                score += 25.0;
            }
            std::swap(game_objects.at(i), game_objects.back());
            game_objects.pop_back();
        }
        else
        {
            ++i;
        }
    }

    // Add new objects to objects
    game_objects.insert(game_objects.end(),
                        new_game_objects.begin(),
                        new_game_objects.end());

    return;
}

void Game::render(sf::RenderWindow& window)
{   

    //std::vector<std::shared_ptr<Game_Object>> new_game_objects {}; //Behövs?

    view.setCenter(player->get_position());
    window.setView(view);

    // Map
    map.render_map(window);

        // Game_Object
    for (auto game_object : game_objects)
    {
        game_object->render(window);
    }
    // HUD

    window.setView(window.getDefaultView());

    player->render_hud(window, score, clock.getElapsedTime().asMilliseconds());
    return;
}

void Game::get_next_state(std::stack<std::shared_ptr<State>>& states)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
    {
        states.pop();
    }
    if (player->has_won())
    {
        sf::Time time1 = clock.getElapsedTime();
        states.pop();
        states.push(std::make_shared<New_hajscore>(score - (int) time1.asSeconds() + 100*player->get_hp()));
    }
    if (player->is_dead())
    {
        states.pop();
        states.push(std::make_shared<Game_Over>());
    }
}

void Game::load_textures()
{   
    add_texture("star", "resources/images/star.png");
    add_texture("grand_star", "resources/images/grand_star.png");
    add_texture("cobble", "resources/images/cobblestone.png");
    add_texture("brick", "resources/images/bricks.png");
    add_texture("player", "resources/images/shooter.png");
    add_texture("explosion", "resources/images/explosion.png");
    add_texture("melee", "resources/images/shark.png");
    add_texture("range", "resources/images/range.png");
    add_texture("boss", "resources/images/stifler_square.png");
    add_texture("projectile", "resources/images/missile.png");
    add_texture("rocket_launcher", "resources/images/rocket_launcher.png");
    add_texture("chainsaw", "resources/images/chainsaw.png");
    add_texture("chainpowerup", "resources/images/chainpowerup.png");
    add_texture("no_texture", "resources/images/no_texture.png");
    add_texture("1", "resources/images/door1.png");
    add_texture("2", "resources/images/door2.png");
    add_texture("3", "resources/images/door3.png");
    add_texture("4", "resources/images/door4.png");
    add_texture("5", "resources/images/door5.png");
    add_texture("6", "resources/images/door6.png");
    add_texture("7", "resources/images/door7.png");
    add_texture("8", "resources/images/door8.png");
    add_texture("9", "resources/images/door9.png");
}

void Game::add_texture(std::string texture_key, std::string texture_source)
{
    if( !game_data.textures[texture_key].loadFromFile(texture_source) )
    {
        game_data.textures[texture_key].loadFromFile("resources/images/no_texture.png");
    }
}

void Game::load_stats()
{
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

    input_file.close();
}

void Game::load_sounds()
{
    if (!game_data.sounds["explosion"].loadFromFile("resources/explosion2.ogg"))
    {
        throw std::logic_error("Could not load exlposion.ogg");
    }
}
