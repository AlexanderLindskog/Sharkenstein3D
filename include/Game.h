#if !defined(GAME)
#define GAME

#include <vector>
#include <SFML/Graphics.hpp>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"

class Game : public State
{
public:
    Game();
    ~Game();
    Game(Game const&) = delete;
    Game& operator=(Game const&) = delete;

    void handle(sf::Event) override;
    void update(sf::Time) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<State*>&) override;
private:
    Map map;
    Game_Object* player;
    std::vector<Game_Object*> game_objects;
    float time;
};

#endif // GAME
