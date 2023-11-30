#if !defined(GAME)
#define GAME

#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"
#include "Player.h"
#include "Data.h"
#include "Enemy.h" //Ok att inkludera?

class Game : public State
{
public:
    Game();
    ~Game() = default;
    Game(Game const&) = delete;
    Game& operator=(Game const&) = delete;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<std::shared_ptr<State>>&) override;
    void load_textures();
    void load_stats();
    void load_sounds();
    void add_texture(std::string, std::string);

private:
    Data game_data;
    Map map;
    std::shared_ptr<Player> player;
    std::vector<std::shared_ptr<Game_Object>> game_objects;
    sf::View view;
    int score;
    sf::Clock clock;
    sf::RenderTexture map_texture;
    sf::Sprite map_sprite;
    //Enemy* test_shark; //Rätt pekare??
};

#endif // GAME
