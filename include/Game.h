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
    void update(sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<State*>&) override;
private:
    //Om view läggs här fungerar koden bara ibland, och det blir
    //olika felmeddelande varjee gång.
    sf::View view;
    
    Map map;
    std::vector<Game_Object*> game_objects;
};

#endif // GAME
