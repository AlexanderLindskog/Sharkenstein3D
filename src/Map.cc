#include "Map.h"
#include "Map_Tile.h"
#include <memory>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <limits>
#include "Data.h"

Map::Map(std::map<std::string,sf::Texture>& textures) 
: map_tiles{}, col_nr{}, row_nr{}, textures{textures}
{
    std::fstream map_file {};
    std::string line {};
                      
    map_file.open("resources/data/map.txt", std::ios::in);
    
    while(std::getline(map_file,line))
    {
        col_nr = 0;
        for (char& c : line)
        {   
            map_tiles.push_back(std::make_shared<Map_Tile>(col_nr, row_nr, c, textures));
            ++col_nr;
        } 
        ++row_nr;
    }
    map_file.close();
}

bool Map::has_collided(float x, float y, double radius)
{   
    int player_row { static_cast<int>(std::floor(x / (64*4)))};
    int player_col { static_cast<int>(std::floor(y / (64*4)))};

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {   
            if( i + player_row >=0 && j + player_col >= 0 && j + player_col < row_nr && i + player_row < col_nr)
            {
                int new_row { static_cast<int>(floor( (x + i * radius) / (64 * 4))) };
                int new_col { static_cast<int>(floor( (y + j * radius) / (64 * 4))) };

                if ( new_row == i + player_row && new_col == j + player_col && map_tiles.at(new_row + col_nr * new_col)->description == '1')
                {
                    return true;
                }
            }
        }
    }
    return false;
}

void Map::render_map(sf::RenderWindow & window, sf::Vector2f const player_pos_vec, float const player_rot, float const player_radius)
{
    // Lista med alla linjer som ska ritas ut
    sf::VertexArray lines(sf::Lines);
    
    // Vektor som pekar i den riktning som spelaren tittar
    sf::Vector2f direction_vec {static_cast<float>(std::cos(player_rot * M_PI / 180)),
                                static_cast<float>(std::sin(player_rot * M_PI / 180))};
    
    // Vektor som är ortagonal mot riktnings vektorn, ger kamera planet.
    sf::Vector2f plane_vec {static_cast<float>(-std::sin(player_rot * M_PI / 180)),
                            static_cast<float>(std::cos(player_rot * M_PI / 180))};

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player_pos_vec.x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player_pos_vec.y / (64*4)))};
    
    // Loopar över 
    for (int x {0}; x <= screen_width; ++x)
    {
        //std::cout << x << std::endl;
        float camera_x {static_cast<float>(x*2.0 / screen_width - 1)};
        sf::Vector2f ray_dir {direction_vec + camera_x * plane_vec };

        int map_x {player_x};
        int map_y {player_y};

        //float delta_x {16 * std::sqrt(1 + (ray_dir.y*ray_dir.y)/(ray_dir.x*ray_dir.x))};
        //float delta_y {16 * std::sqrt(1 + (ray_dir.x*ray_dir.x)/(ray_dir.y*ray_dir.y))};

        float delta_x {std::abs(1 / ray_dir.x)};
        float delta_y {std::abs(1 / ray_dir.y)};

        //std::cout << "delta_x " << delta_x << std::endl;
        //std::cout << "delta_y " << delta_y << std::endl;

        //int step_x {static_cast<int>(std::copysign(1, ray_dir.x))};
        //int step_y {static_cast<int>(std::copysign(1, ray_dir.y))};

        //std::cout << "step_x " << step_x << std::endl;
        //std::cout << "step_y " << step_y << std::endl;

        //float side_dist_x {static_cast<float>((step_x * (map_x - player_pos_vec.x / 256) + 0.5 + 0.5 * step_x) * delta_x)};
        //float side_dist_y {static_cast<float>((step_y * (map_y - player_pos_vec.y / 256) + 0.5 + 0.5 * step_x) * delta_y)};

       // float side_dist_x {static_cast<float>((step_x * (map_x - player_pos_vec.x / 256) + (0.5 * step_x)) * delta_x)};
        //float side_dist_y {static_cast<float>((step_y * (map_y - player_pos_vec.y / 256) + (0.5 * step_y)) * delta_y)};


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


        //std::cout << "side_dist_x " << side_dist_x << std::endl;
        //std::cout << "side_dist_y " << side_dist_y << std::endl;

        float distance_wall {};

        int side {};
        int color;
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
            if (map_tiles.at(map_x + col_nr * map_y)->description == '1')
            {
                color = 1;
                break;
            }
            else if (map_tiles.at(map_x + col_nr * map_y)->description == '9')
            {
                color = 9;
                break;
            }
        }
        if (side == 0)
        {
            distance_wall = (side_dist_x-delta_x);// / std::sin(std::acos(scalar_prod(plane_vec,ray_dir)/(len(plane_vec)*len(ray_dir))));
            int draw_start = drawstart(distance_wall);
            int draw_end = drawend(distance_wall);

            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color(0,0,255),sf::Vector2f(x,0.f)));
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color(0,0,255),sf::Vector2f(x,64.f))); 
       
            lines.append(sf::Vertex(sf::Vector2f(x, screen_height), sf::Color(169,200,69))); 
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color(169,200,69)));

            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color(211,211,211))); 
            lines.append(sf::Vertex(sf::Vector2f(x, 0), sf::Color(211,211,211)));
        }
        else
        {
            distance_wall = (side_dist_y-delta_y);// / std::sin(std::acos(scalar_prod(plane_vec,ray_dir)/(len(plane_vec)*len(ray_dir))));
            int draw_start = drawstart(distance_wall);
            int draw_end = drawend(distance_wall);

            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color(0,0,200),sf::Vector2f(x,0.f)));
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color(0,0,200),sf::Vector2f(x,64.f))); 

            lines.append(sf::Vertex(sf::Vector2f(x, screen_height), sf::Color(169,200,69))); 
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color(169,200,69)));

            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color(211,211,211))); 
            lines.append(sf::Vertex(sf::Vector2f(x, 0), sf::Color(211,211,211)));
        }


        //lines.append(sf::Vertex(sf::Vector2f(x,0.5 * screen_height +x), sf::Color::Red));
        //lines.append(sf::Vertex(sf::Vector2f(x,0.5 * screen_height -x), sf::Color::Red));
        //std::cout << distance_wall << std::endl;
        


    }
    window.draw(lines,&textures["cobble"]);
    return;
}

int Map::drawstart(float const distance_wall)
{
    if (distance_wall <= std::numeric_limits<float>::epsilon()) 
    {
        return 0;
    }
    float line_height {static_cast<float>(2 * wall_height / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * screen_height)};
    float draw_start {draw_midpoint - line_height / 2};
    //std::cout << "draw start " << draw_start << std::endl;

    return draw_start;
}

int Map::drawend(float const distance_wall)
{
    if (distance_wall <= std::numeric_limits<float>::epsilon()) 
    {
        return screen_height - 1;
    }
    float line_height {static_cast<float>(2 *wall_height / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * screen_height)};
    float draw_end {draw_midpoint + line_height / 2};
    //std::cout << "draw end " << draw_end << std::endl;

    return draw_end;
}

float Map::len(sf::Vector2f const vect)
{
    return std::sqrt(vect.x*vect.x + vect.y * vect.y);
}

float Map::scalar_prod(sf::Vector2f const vect1, sf::Vector2f const vect2)
{
    return vect1.x*vect2.x + vect1.y*vect2.y; 
}





/*
        lines.append(sf::Vertex(sf::Vector2f(x, 0), sf::Color::Red));
        lines.append(sf::Vertex(sf::Vector2f(x, 360), sf::Color::Red));

        lines.append(sf::Vertex(sf::Vector2f(x, 361), sf::Color::Blue));
        lines.append(sf::Vertex(sf::Vector2f(x, 720), sf::Color::Blue));
*/









