#if !defined(GAME)
#define GAME

#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"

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
    void get_next_state(std::stack<State*>&) override;
private:
    Map map;
    std::vector<Game_Object*> game_objects;
    sf::View view;
};

#endif // GAME
