#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <list>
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
#include "Minipowerup.h"
#include "Shotgunpowerup.h"


unsigned const screenw {1280};
unsigned const screenh {720};

Game::Game()
: State{"atdoomsgate.ogg"}, game_data{}, map{game_data.textures}, player{}, game_objects{},
  view{sf::Vector2f(screenw/2, screenh/2), sf::Vector2f(screenw, screenh)}, 
  score{}, clock{}
{   
    load_textures();
    load_stats();
    load_sounds();

    view.zoom(1.f);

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
        case 'B':  // Boss
            game_data.boss_spawn = sf::Vector2f(current_x, current_y);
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
        case 'm': // Minipoweup
            game_objects.push_back(std::make_shared<Minipowerup>(current_x, current_y, game_data, Data_desc {"minipowerup", "minipowerup"}, 0));
            map_tile -> description = ' ';
            break;
        case 's': // Shotgunpowerup
            game_objects.push_back(std::make_shared<Shotgunpowerup>(current_x, current_y, game_data, Data_desc {"shotgunpowerup", "shotgunpowerup"}, 0));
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
{}

void Game::update(sf::RenderWindow&, sf::Time const& t_delta)
{
    Game_Object_Vector new_game_objects {};

    //FPS-counter
    std::cout << 1 / t_delta.asSeconds() << std::endl;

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
            if (dynamic_cast<Melee*>(game_objects.at(i).get()))
            {
                score += 100.0;
            }
            else if (dynamic_cast<Range*>(game_objects.at(i).get()))
            {
                score += 200.0;
            }
            else if (dynamic_cast<Boss*>(game_objects.at(i).get()))
            {
                score += 500.0;
            }
            else if (dynamic_cast<Star*>(game_objects.at(i).get()))
            {
                auto unlock_doors = game_data.doors.find(game_data.stars - player->get_stars_left());
                
                if (unlock_doors != game_data.doors.end())
                {
                    for (auto const& unlock_door : unlock_doors->second)
                    {
                        int map_tile_nr {unlock_door.x + unlock_door.y * map.col_nr};
                        map.map_tiles.at(map_tile_nr) = std::make_shared<Map_Tile>(unlock_door.x, unlock_door.y, ' ', game_data.textures);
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


void Game::render_debug(sf::RenderWindow& window)
{       
    view.setCenter(player->get_position());
    window.setView(view);

    // Map
    map.render_map_2D(window);


    /////////////////////////////////////////////////////////////
    
    // Rita ut några av raycasting raysen
    sf::VertexArray lines(sf::Lines);
    float player_rot = player -> get_angle();
    sf::Vector2f player_pos_vec= player ->get_position();

    // Vektor som pekar i den riktning som spelaren tittar
    sf::Vector2f direction_vec {static_cast<float>(std::cos(player_rot * M_PI / 180)),
                                static_cast<float>(std::sin(player_rot * M_PI / 180))};
    
    // Vektor som är ortagonal mot riktnings vektorn, ger kamera planet.
    sf::Vector2f plane_vec {static_cast<float>(- std::sin(player_rot * M_PI / 180)),
                            static_cast<float>(std::cos(player_rot * M_PI / 180))};

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player_pos_vec.x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player_pos_vec.y / (64*4)))};
    
    // Loopar över 
    for (int x {0}; x <= 1280; x += 128)
    {
        float camera_x {static_cast<float>(x*2.0 / 1280 - 1)};
        sf::Vector2f ray_dir {direction_vec + camera_x * plane_vec };

        int map_x {player_x};
        int map_y {player_y};

        float delta_x {std::abs(1/ray_dir.x)};
        float delta_y {std::abs(1/ray_dir.y)};

        int step_x {};
        int step_y {};

        float side_dist_x {};
        float side_dist_y {};

        if (ray_dir.x < 0)
        {
            step_x = -1;
            side_dist_x = (player_pos_vec.x/256 - map_x) * delta_x;
        }
        else
        {
            step_x = 1;
            side_dist_x = (-player_pos_vec.x/256 + map_x + 1.0) * delta_x;

        }
        if (ray_dir.y < 0)
        {
            step_y = -1;
            side_dist_y = (player_pos_vec.y/256 - map_y) * delta_y;
        }
        else
        {
            step_y = 1;
            side_dist_y = (-player_pos_vec.y/256 + map_y + 1.0) * delta_y;
        }

        float distance_wall {};

        int side {};
        while(1)
        {
            if(side_dist_x < side_dist_y)
            {
                side_dist_x += delta_x;
                map_x += step_x;
                side = 0;
            }
            else
            {
                side_dist_y += delta_y;
                map_y += step_y;
                side = 1;
            }
                if (map.map_tiles.at(map_x + map.col_nr * map_y)->description != ' ')
            {
                break;
            }
        }
        if (side == 0)
        {
            distance_wall = side_dist_x - delta_x;     
        }
        else
        {
            distance_wall = side_dist_y - delta_y;
        }
        lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x, player_pos_vec.y), sf::Color::Blue));
        lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 256*distance_wall*ray_dir.x , player_pos_vec.y+ 256*distance_wall*ray_dir.y ), sf::Color::Blue));  
    }

    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x, player_pos_vec.y), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 50*direction_vec.x, player_pos_vec.y+50*direction_vec.y ), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 50*direction_vec.x+ 50*plane_vec.x, player_pos_vec.y+50*direction_vec.y + 50*plane_vec.y), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 50*direction_vec.x- 50*plane_vec.x, player_pos_vec.y+50*direction_vec.y - 50*plane_vec.y), sf::Color::Red));

    window.draw(lines);
}
    /////////////////////////////////////////////////////////////

void Game::render(sf::RenderWindow& window)
{   
    window.setView(view);
    map.render_map(window, player->get_position(), player->get_angle(), player->get_radius());
    
    // Loopa över alla game_objects och rita dem som är ok
    // förberäkna vissa saker
    float cos_var {static_cast<float>(std::cos(M_PI_4 - player->get_angle() * M_PI / 180))};
    float sin_var {static_cast<float>(std::sin(M_PI_4 - player->get_angle() * M_PI / 180))};
    
    std::list< std::pair< float, std::shared_ptr<Game_Object> > > game_object_list;

    for ( auto iterator : game_objects)
    {
        // ska den ritas ut, dvs ligger den i fov konen
        sf::Vector2f current_pos{iterator->get_position() - player->get_position()};
        sf::Vector2f based_vect{current_pos.x * cos_var - current_pos.y * sin_var, 
                                current_pos.x * sin_var + current_pos.y * cos_var};

        float straight_len {static_cast<float>(1/std::sqrt(2)*(based_vect.x + based_vect.y))};
        
        based_vect.x += iterator->get_radius();
        based_vect.y += iterator->get_radius();

        if (based_vect.x > 0 && based_vect.y > 0)
        {
            game_object_list.push_back( make_pair(current_pos.x * current_pos.x
                                                  + current_pos.y * current_pos.y, iterator));
            
        }
    }

    game_object_list.sort();
    game_object_list.reverse();

    for (auto iterator : game_object_list)
    {
        sf::Vector2f current_pos{iterator.second->get_position() - player->get_position()};
        sf::Vector2f based_vect{current_pos.x * cos_var - current_pos.y * sin_var, 
                                current_pos.x * sin_var + current_pos.y * cos_var};

        iterator.second->render(window, based_vect, map.len_to_wall);
    }

    //game_objects.at(i)->render(window, based_vect, map.len_to_wall);
    //Implementation av minimap.

    
    sf::RectangleShape black_box;
    black_box.setSize(sf::Vector2f(1280 * 0.3, 720 * 0.3));
    black_box.setPosition(sf::Vector2f(1280 * 0.7, 0));
    black_box.setFillColor(sf::Color::Black);
    window.draw(black_box);
    

    view.setCenter(player->get_position());
    view.setViewport(sf::FloatRect(0.7f, 0.f, 0.3f, 0.3f));
    view.zoom(4.f);
    window.setView(view);
    
    map.render_map_2D(window);
    
    view.setViewport(sf::FloatRect(0.f,0.f,1.f,1.f));
    view.zoom(0.25f);
    view.setCenter(screenw / 2, screenh / 2);
    window.setView(window.getDefaultView());
    
    // HUD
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
    add_texture("cobble_with_star","resources/images/cobble_star.png");
    add_texture("brick", "resources/images/Wall1.png");
    add_texture("player", "resources/images/shooter.png");
    add_texture("explosion", "resources/images/explosion.png");
    add_texture("melee", "resources/images/newmelee.png");
    add_texture("range", "resources/images/newrange.png");
    add_texture("boss", "resources/images/stifler_square.png");
    add_texture("projectile", "resources/images/missile.png");
    add_texture("rocket_launcher", "resources/images/animation.png");
    add_texture("chainsaw", "resources/images/chainsaw.png");
    add_texture("chainpowerup", "resources/images/chainpowerup.png");
    add_texture("minigun", "resources/images/minigun2.png");
    add_texture("minipowerup", "resources/images/minipowerup.png");
    add_texture("shotgun", "resources/images/shotgun.png");
    add_texture("shotgunpowerup", "resources/images/shotgunpowerup.png");
    add_texture("no_texture", "resources/images/no_texture.png");
    add_texture("wood_floor","resources/images/spruce_planks.png");
    add_texture("stone_roof","resources/images/blackstone.png");
    add_texture("wood_wall", "resources/images/acacia_trapdoor.png");
    add_texture("blomma", "resources/images/tinted_glass.png");
    add_texture("door", "resources/images/door3d.png");
    add_texture("floor1", "resources/images/floor1.png");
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
    if (!game_data.sounds["damage"].loadFromFile("resources/minecraft_damage.ogg"))
    {
        throw std::logic_error("Could not load minecraft_damage.ogg");
    }
    if (!game_data.sounds["chainsaw_start_sound"].loadFromFile("resources/chainsaw_start_sound.ogg"))
    {
        throw std::logic_error("Could not load chainsaw_start_sound.ogg");
    }
}
