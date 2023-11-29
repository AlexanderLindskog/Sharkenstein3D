#include "Map.h"
#include "Map_Tile.h"
#include <memory>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

Map::Map(std::map<std::string,sf::Texture>& textures) 
: map_tiles{}, col_nr{}, row_nr{}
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
    sf::Vector2f direction_vec {static_cast<float>(player_radius * std::cos(player_rot * M_PI / 180)),
                                static_cast<float>(player_radius * std::sin(player_rot * M_PI / 180))};
    
    // Vektor som är ortagonal mot riktnings vektorn, ger kamera planet.
    sf::Vector2f plane_vec {static_cast<float>(- player_radius * std::sin(player_rot * M_PI / 180)),
                            static_cast<float>(player_radius * std::cos(player_rot * M_PI / 180))};

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player_pos_vec.x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player_pos_vec.y / (64*4)))};
    
    // Loopar över 
    for (int x {0}; x <= screen_width; ++x)
    {

        float camera_x {static_cast<float>(x*2.0 / screen_width - 1)};
        sf::Vector2f ray_dir {direction_vec + camera_x * plane_vec };

        int map_x {player_x};
        int map_y {player_y};

        float delta_x {64* 4 * std::sqrt(1 + (ray_dir.y*ray_dir.y)/(ray_dir.x*ray_dir.x))};
        float delta_y {64* 4 * std::sqrt(1 + (ray_dir.x*ray_dir.x)/(ray_dir.y*ray_dir.y))};


        //std::cout << "delta_x " << delta_x << std::endl;
        //std::cout << "delta_y " << delta_y << std::endl;

        int step_x {static_cast<int>(std::copysign(1, ray_dir.x))};
        int step_y {static_cast<int>(std::copysign(1, ray_dir.y))};

        //std::cout << "step_x " << step_x << std::endl;
        //std::cout << "step_y " << step_y << std::endl;

        //float side_dist_x {static_cast<float>((step_x * (map_x - player_pos_vec.x / 256) + 0.5 + 0.5 * step_x) * delta_x)};
        //float side_dist_y {static_cast<float>((step_y * (map_y - player_pos_vec.y / 256) + 0.5 + 0.5 * step_x) * delta_y)};

        float side_dist_x {static_cast<float>((step_x * (map_x - player_pos_vec.x / 256) + (0.5 * step_x)) * delta_x)};
        float side_dist_y {static_cast<float>((step_y * (map_y - player_pos_vec.y / 256) + (0.5 * step_y)) * delta_y)};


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
            distance_wall = std::sin(std::acos(scalar_prod(plane_vec,ray_dir)/(len(plane_vec)*len(ray_dir))))*(side_dist_x-delta_x-len(ray_dir));
            int draw_start = drawstart(distance_wall);
            int draw_end = drawend(distance_wall);

            if (color == 1)
            {
            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color::Blue));
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color::Blue)); 
            }
            else
            {
                lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color::Red));
                lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color::Red)); 
            } 
        }
        else
        {
            distance_wall = std::sin(std::acos(scalar_prod(plane_vec,ray_dir)/(len(plane_vec)*len(ray_dir))))*(side_dist_y-delta_y-len(ray_dir));
            int draw_start = drawstart(distance_wall);
            int draw_end = drawend(distance_wall);

            if (color == 1)
            {
            lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color::Blue));
            lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color::Blue)); 
            }
            else
            {
                lines.append(sf::Vertex(sf::Vector2f(x, draw_start), sf::Color::Red));
                lines.append(sf::Vertex(sf::Vector2f(x, draw_end), sf::Color::Red));
            }

        }

        //lines.append(sf::Vertex(sf::Vector2f(x,0.5 * screen_height +x), sf::Color::Red));
        //lines.append(sf::Vertex(sf::Vector2f(x,0.5 * screen_height -x), sf::Color::Red));
        //std::cout << distance_wall << std::endl;
        


    }
    window.draw(lines);
    return;
}

int Map::drawstart(int const distance_wall)
{
    if (distance_wall <= 0) 
    {
        return 0;
    }

    int line_height {static_cast<int>(screen_height / distance_wall)};
    int draw_midpoint {static_cast<int>(0.5 * screen_height)};
    int draw_start {draw_midpoint - line_height / 2};
    //std::cout << "draw start " << draw_start << std::endl;

    return draw_start;
}

int Map::drawend(int const distance_wall)
{
    if (distance_wall <= 0) 
    {
        return screen_height - 1;
    }

    int line_height {static_cast<int>(screen_height / distance_wall)};
    int draw_midpoint {static_cast<int>(0.5 * screen_height)};
    int draw_end {draw_midpoint + line_height / 2};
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
int Map::drawstart(int const distance_wall)
{
    int line_height {static_cast<int>(screen_height / distance_wall)};
    int draw_start {static_cast<int>(-line_height * 0.5 + screen_height * 0.5)};
    std::cout << "draw start " << draw_start << std::endl;
    if (draw_start < 0)
    {
        return 0;
    }
    else
    {
        return draw_start;
    }
}

int Map::drawend(int const distance_wall)
{
    int line_height {static_cast<int>(screen_height / distance_wall)};
    int draw_end {static_cast<int>(line_height * 0.5 + screen_height * 0.5)};
    std::cout << "draw end " << draw_end << std::endl;
    if (draw_end >= screen_height)
    {
        return screen_height - 1;
    }
    else
    {
        return draw_end;
    }
}
*/


/*
        lines.append(sf::Vertex(sf::Vector2f(x, 0), sf::Color::Red));
        lines.append(sf::Vertex(sf::Vector2f(x, 360), sf::Color::Red));

        lines.append(sf::Vertex(sf::Vector2f(x, 361), sf::Color::Blue));
        lines.append(sf::Vertex(sf::Vector2f(x, 720), sf::Color::Blue));
*/









