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

    texture_image_floor.loadFromFile("resources/images/blackstone.png");
    texture_image_ciel.loadFromFile("resources/images/spruce_planks.png");
    floor_ceil_image.create(1280, 720);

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
    // Pixlar som bygger upp golvet/ taket.
    //sf::VertexArray floor(sf::Points);
    //sf::VertexArray ceiling(sf::Points);
    
    // Vektor som pekar i den riktning som spelaren tittar
    sf::Vector2f direction_vec {static_cast<float>(std::cos(player_rot * M_PI / 180)),
                                static_cast<float>(std::sin(player_rot * M_PI / 180))};
    
    // Vektor som är ortagonal mot riktnings vektorn, ger kamera planet.
    sf::Vector2f plane_vec {static_cast<float>(-std::sin(player_rot * M_PI / 180)),
                            static_cast<float>(std::cos(player_rot * M_PI / 180))};

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player_pos_vec.x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player_pos_vec.y / (64*4)))};
    

    //////////////////////////////////////////////////////////////////////////

    
    

    
    

    //////////////////////////////////////////////////////////////////////////

    std::vector<float> y_vector {};
    y_vector.reserve(screen_width);

    // wall casting
    for (int x {0}; x <= screen_width; ++x)
    {
        float camera_x {static_cast<float>(x*2.0 / screen_width - 1)};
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
        int tile_texture{};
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
                tile_texture = 1;
                break;
            }
            else if (map_tiles.at(map_x + col_nr * map_y)->description == '9')
            {
                tile_texture = 9;
                break;
            }
        }

        int draw_start{};
        int draw_end{};
        sf::Color color {0,0,0};

        if (side == 0)
        {
            distance_wall = (side_dist_x-delta_x);
            draw_start = drawstart(distance_wall);
            draw_end = drawend(distance_wall);
            if (distance_wall < fade_dist)
            {
                color.r = 255 * (1 - distance_wall / fade_dist);
                color.g = 255 * (1 - distance_wall / fade_dist);
                color.b = 255 * (1 - distance_wall / fade_dist);
            }          
        }
        else
        {
            distance_wall = (side_dist_y-delta_y);
            draw_start = drawstart(distance_wall);
            draw_end = drawend(distance_wall);
            if (distance_wall < fade_dist)
            {
                color.r = 200 * (1 - distance_wall / fade_dist);
                color.g = 200 * (1 - distance_wall / fade_dist);
                color.b = 200 * (1 - distance_wall / fade_dist);
            }
        }

        y_vector.push_back(draw_end - 1);

        

        // Hitta den relativa textur kordinaten
        float wall_x{};
        // krockar med x-vägg
        if (side == 0)
        {
            wall_x = player_pos_vec.y/256 + distance_wall * ray_dir.y; 
        }
        // krockar med y-vägg
        else
        {
            wall_x = player_pos_vec.x/256 + distance_wall * ray_dir.x;
        }

        wall_x -= std::floor(wall_x);

        int tex_x {static_cast<int>(wall_x*64)};

        if ((side == 0 && ray_dir.x > 0) || (side == 1 && ray_dir.y < 0))
        {
            tex_x = 64 - tex_x - 1;            
        }

        // Väggar
        lines.append(sf::Vertex(sf::Vector2f(x, draw_start),
                     color,sf::Vector2f(tex_x,0.f)));
        lines.append(sf::Vertex(sf::Vector2f(x, draw_end),
                     color,sf::Vector2f(tex_x,64.f))); 

        /*
        // Golv (eller tak?)
        lines.append(sf::Vertex(sf::Vector2f(x, screen_height), 
                     sf::Color(169,200,69))); 
        lines.append(sf::Vertex(sf::Vector2f(x, draw_end), 
                     sf::Color(169,200,69)));

        // Tak (eller golv?)
        lines.append(sf::Vertex(sf::Vector2f(x, draw_start), 
                     sf::Color(211,211,211))); 
        lines.append(sf::Vertex(sf::Vector2f(x, 0), 
                     sf::Color(211,211,211))); 
        */

    }

    float pos_z = screen_width/4;
    for (int y {screen_height/2}; y < screen_height; y += 2)
    {
        // vektorer som spänner upp fov-konen
        sf::Vector2f ray_dir_0 {direction_vec - plane_vec };
        sf::Vector2f ray_dir_1 {direction_vec + plane_vec };

        int p = y - screen_height / 2;
        
        float row_distance = pos_z/p;

        // Vektor som itereras med för att stega upp en pixel
        sf::Vector2f floor_step {row_distance/screen_width * (ray_dir_1-ray_dir_0)};
        
        // Vektor som pekar på första positionen.
        sf::Vector2f floor_vec {player_pos_vec + 256*row_distance*ray_dir_0 
                                - 2.f * 256.f * floor_step};

        for(int x{0}; x < screen_width; x += 2)
        {
            floor_vec = floor_vec + 2.f * 256.f * floor_step;
            
            if (y < y_vector.at(x))
            {
                continue;
            }
            
            sf::Vector2i cell { static_cast<int>(std::floor(floor_vec.x / (256))),
                                static_cast<int>(std::floor(floor_vec.y / (256)))};
            
            sf::Vector2f tex_cord_floor { 63*(floor_vec.x / (256.f) - cell.x),
                                          63*(floor_vec.y / (256.f) - cell.y)};
            
            //Skapa texur för golv och tak ifall inuti view-distance (fade_dist)
            if (row_distance < fade_dist)
            {
                //Skapa texturen för golvet.
                pixel_color = texture_image_floor.getPixel(tex_cord_floor.x, tex_cord_floor.y);

                pixel_color.r = pixel_color.r * (1 - row_distance / (fade_dist * 1));
                pixel_color.g = pixel_color.g * (1 - row_distance / (fade_dist * 1));
                pixel_color.b = pixel_color.b * (1 - row_distance / (fade_dist * 1));

                floor_ceil_image.setPixel(x    , y    , pixel_color);
                floor_ceil_image.setPixel(x    , y + 1, pixel_color);
                floor_ceil_image.setPixel(x + 1, y    , pixel_color);
                floor_ceil_image.setPixel(x + 1, y + 1, pixel_color);

                //Skapa texturen för taket.
                pixel_color = texture_image_ciel.getPixel(tex_cord_floor.x, tex_cord_floor.y);

                pixel_color.r = pixel_color.r * (1 - row_distance / (fade_dist * 1));
                pixel_color.g = pixel_color.g * (1 - row_distance / (fade_dist * 1));
                pixel_color.b = pixel_color.b * (1 - row_distance / (fade_dist * 1));

                floor_ceil_image.setPixel(x    , screen_height - y - 1, pixel_color);
                floor_ceil_image.setPixel(x    , screen_height - y - 2, pixel_color);
                floor_ceil_image.setPixel(x + 1, screen_height - y - 1, pixel_color);
                floor_ceil_image.setPixel(x + 1, screen_height - y - 2, pixel_color);
            }
            //floor.append(sf::Vertex(sf::Vector2f(x,y),tex_cord_floor));
            //ceiling.append(sf::Vertex(sf::Vector2f(x,screen_height - y - 1),tex_cord_floor));
        }
    }
    
    //Rendera ut golv + tak som en sprite med framtagna texturen.
    floor_ceil_text.loadFromImage(floor_ceil_image);
    floor_ceil_sprite.setTexture(floor_ceil_text);
    window.draw(floor_ceil_sprite);
    
    //Om man vill se texturen som skapats
    //floor_image.saveToFile("resources/images/floor_ceiling.png");
    
    /*
    sf::RenderStates states_floor;
    sf::RenderStates states_ceil;
    states_floor.texture = &textures["wood_floor"];
    states_ceil.texture = &textures["cobble"];
    window.draw(floor,states_floor);
    window.draw(ceiling,states_ceil);
    */

    /*
    sf::VertexArray shade(sf::Quads);
    shade.append(sf::Vertex(sf::Vector2f(0,720),sf::Color(10,10,10,0)));
    shade.append(sf::Vertex(sf::Vector2f(0,360),sf::Color(10,10,10,255)));
    shade.append(sf::Vertex(sf::Vector2f(1280,360),sf::Color(10,10,10,255)));
    shade.append(sf::Vertex(sf::Vector2f(1280,720),sf::Color(10,10,10,0)));
    
    shade.append(sf::Vertex(sf::Vector2f(0,360),sf::Color(10,10,10,255)));
    shade.append(sf::Vertex(sf::Vector2f(0,0),sf::Color(10,10,10,0)));
    shade.append(sf::Vertex(sf::Vector2f(1280,0),sf::Color(10,10,10,0)));
    shade.append(sf::Vertex(sf::Vector2f(1280,360),sf::Color(10,10,10,255)));
    window.draw(shade);
    */

    sf::RenderStates states;
    states.texture = &textures["brick"];
    window.draw(lines,states);
    return;
}

int Map::drawstart(float const distance_wall)
{
    float line_height {static_cast<float>((screen_width / 2) / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * screen_height)};
    float draw_start {draw_midpoint - line_height / 2};

    return draw_start;
}

int Map::drawend(float const distance_wall)
{
    float line_height {static_cast<float>((screen_width / 2) / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * screen_height)};
    float draw_end {draw_midpoint + line_height / 2};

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
