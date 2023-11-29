#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <typeinfo>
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

unsigned const screenw {1280};
unsigned const screenh {720};

Game::Game()
: State{"atdoomsgate.ogg"}, game_data{}, map{game_data.textures}, player{}, game_objects{}, 
  view{sf::Vector2f(100.f,100.f),sf::Vector2f(screenw,screenh)}, 
  score{}, clock{}, map_texture{}, map_sprite{}
{   
    load_textures();
    view.zoom(2.f);

    int map_size_x {};
    int map_size_y {};

    // en ruta 64*4 = 256
    //Skapar en spelare, sätter position senare
    player = std::make_shared<Player>(0, 0, game_data, 0, map);
    game_objects.push_back(player);
    player->init_weapon(game_objects);

    // Spawn Game_Objects from Map
    for (auto const& map_tile : map.map_tiles)
    {   
        int current_x = (map_tile -> x)*4*64 + 2*64;
        int current_y = (map_tile -> y)*4*64 + 2*64;

        switch (map_tile -> description)
        {
        case '2':
            // lägg in stjärnor på plater där det står 2
            game_objects.push_back(std::make_shared<Star>(static_cast<float>(current_x), static_cast<float>(current_y), game_data, 0));
            break;
        case '3':
            // lägg in hajar på platser där det står 3
            game_objects.push_back(std::make_shared<Melee>(static_cast<float>(current_x), static_cast<float>(current_y), game_data, 0, player, map));
            break;
        case '5':
            // lägg in range på platser där det står 5
            game_objects.push_back(std::make_shared<Range>(static_cast<float>(current_x), static_cast<float>(current_y), game_data, 0, player, map));
            break;
        case '4':
            // lägg till spelare på platser där det står 4
            player->set_position(static_cast<float>(current_x), static_cast<float>(current_y));
            break;
        case 'C':
            // lägg in powerup på plater där det står C
            game_objects.push_back(std::make_shared<Power_Up>(current_x, current_y, game_data, 0));
            break;
        default:
            break;
        }
        if (map_tile->x > map_size_x)
        { 
            map_size_x = map_tile->x;
        }
        if (map_tile->y > map_size_y)
        { 
            map_size_y = map_tile->y;
        }
    }

    // Make Map_Tiles a single sprite
    map_texture.create((map_size_x + 1) * 256, (map_size_y + 1) * 256);
    for (auto const& map_tile : map.map_tiles)
    {
        map_texture.draw(map_tile->sprite);
    }
    map_texture.display();
    map_sprite.setTexture(map_texture.getTexture());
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
            if (typeid(game_objects.at(i)) == typeid(Melee))
            {
                score += 100.0;
            }
            else if (typeid(game_objects.at(i)) == typeid(Range))
            {
                score += 200.0;
            }
            else if (typeid(game_objects.at(i)) == typeid(Boss))
            {
                score += 500.0;
            }
            else if (typeid(game_objects.at(i)) == typeid(Star))
            {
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
    view.setCenter(player->get_position());
    window.setView(view);

    // Map
    window.draw(map_sprite);


    /////////////////////////////////////////////////////////////
        
    // Rita ut några av raycasting raysen
    sf::VertexArray lines(sf::Lines);
    float player_radius =  player -> get_radius();
    float player_rot = player -> get_angle();
    sf::Vector2f player_pos_vec= player ->get_position();

    // Vektor som pekar i den riktning som spelaren tittar
    sf::Vector2f direction_vec {static_cast<float>(std::cos(player_rot * M_PI / 180)),
                                static_cast<float>(std::sin(player_rot * M_PI / 180))};
    
    // Vektor som är ortagonal mot riktnings vektorn, ger kamera planet.
    sf::Vector2f plane_vec {static_cast<float>(- std::sin(player_rot * M_PI / 180)),
                            static_cast<float>(std::cos(player_rot * M_PI / 180))};

    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x, player_pos_vec.y), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 200*direction_vec.x, player_pos_vec.y+200*direction_vec.y ), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 200*direction_vec.x+ 200*plane_vec.x, player_pos_vec.y+200*direction_vec.y + 200*plane_vec.y), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + 200*direction_vec.x- 200*plane_vec.x, player_pos_vec.y+200*direction_vec.y - 200*plane_vec.y), sf::Color::Red));


    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player_pos_vec.x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player_pos_vec.y / (64*4)))};
    
    // Loopar över 
    for (int x {0}; x <= 1280; x += 128)
    {
        float camera_x {static_cast<float>(x * 2.0 / 1280 - 1)};
        sf::Vector2f ray_dir {direction_vec + camera_x * plane_vec };

        int map_x {player_x};
        int map_y {player_y};

        float delta_x {64* 4 * std::sqrt(1 + (ray_dir.y*ray_dir.y)/(ray_dir.x*ray_dir.x))};
        float delta_y {64* 4 * std::sqrt(1 + (ray_dir.x*ray_dir.x)/(ray_dir.y*ray_dir.y))};

        //int step_x {static_cast<int>(std::copysign(1, ray_dir.x))};
        //int step_y {static_cast<int>(std::copysign(1, ray_dir.y))};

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

        //float side_dist_x {static_cast<float>((step_x * (map_x - player_pos_vec.x / 256) + (0.5 * step_x)) * delta_x)};
        //float side_dist_y {static_cast<float>((step_y * (map_y - player_pos_vec.y / 256) + (0.5 * step_y)) * delta_y)};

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
                if (map.map_tiles.at(map_x + map.col_nr * map_y)->description == '1')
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
        lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + distance_wall*ray_dir.x , player_pos_vec.y+ distance_wall*ray_dir.y ), sf::Color::Blue));


        
    }
    window.draw(lines);
    
}
    /////////////////////////////////////////////////////////////

void Game::render_3D(sf::RenderWindow& window)
{   
    map.render_map(window, player->get_position(), player->get_angle(), player->get_radius());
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
    game_data.textures["no_texture"].loadFromFile("resources/images/no_texture.png");
    game_data.textures["cobble"].loadFromFile("resources/images/cobblestone.png");
    game_data.textures["brick"].loadFromFile("resources/images/bricks.png");
    game_data.textures["player"].loadFromFile("resources/images/shooter.png");
    game_data.textures["explosion"].loadFromFile("resources/images/explosion.png");
    game_data.textures["star"].loadFromFile("resources/images/star.png");
    game_data.textures["melee"].loadFromFile("resources/images/shark.png");
    game_data.textures["range"].loadFromFile("resources/images/range.png");
    game_data.textures["boss"].loadFromFile("resources/images/stifler_square.png");
    game_data.textures["projectile"].loadFromFile("resources/images/missile.png");
    game_data.textures["rocket_launcher"].loadFromFile("resources/images/rocket_launcher.png");
    game_data.textures["chainsaw"].loadFromFile("resources/images/chainsaw.png");
    game_data.textures["chainpowerup"].loadFromFile("resources/images/chainpowerup.png");
}