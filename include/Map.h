#if !defined(MAP)
#define MAP

#include <memory>
#include <SFML/Graphics.hpp>
#include <vector>
#include "Map_Tile.h"



class Map
{
public:
    Map(std::map<std::string,sf::Texture>&);

    void move_map();
    void render_map(sf::RenderWindow &, sf::Vector2f const, float const, float const);
    void render_map_2D(sf::RenderWindow&);
    void build_texture();
    bool has_collided(float, float, double);
    int drawend(float const);
    int drawstart(float const);
    float len(sf::Vector2f);
    float scalar_prod(sf::Vector2f, sf::Vector2f);
    void create_walls(sf::Vector2f const&, sf::Vector2f &, sf::Vector2f &);
    void create_floor_ceil_sprite(sf::Vector2f const&, sf::Vector2f &, sf::Vector2f &);

    std::vector< std::shared_ptr<Map_Tile> > map_tiles;

    std::map<std::string,sf::Texture>& textures;
    std::vector<float> y_vector;
    int col_nr;
    int row_nr;
    int screen_width = 1280;
    int screen_height = 720;
    int map_width = 50;
    int map_height = 20;
    int wall_height = 256;
    int fade_dist = 15;
    sf::Image texture_image_floor;
    sf::Image texture_image_ciel;
    sf::Texture floor_ceil_text;
    sf::Sprite floor_ceil_sprite;
    sf::Image floor_ceil_image;
    sf::Color pixel_color;
    sf::VertexArray wall_lines;
    sf::VertexArray door_lines;
    std::vector<float> len_to_wall;
    sf::Sprite sprite;

private:
    sf::RenderTexture texture_2D;
    sf::RenderTexture texture_2D_ceiling;
    sf::RenderTexture wall_render_texture;
    sf::Sprite wall_sprite;
    
    sf::Vector2i size;
};

#endif // MAP
