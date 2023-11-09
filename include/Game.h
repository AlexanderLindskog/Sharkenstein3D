#if !defined(GAME)
#define GAME

#include <vector>

#include "Game_Object.h"
#include "Map.h"
#include "State.h"

class Game : public State
{
public:
    Game() = default;
    ~Game();
    
    void handle() override;
    void update() override;
    void render() override;
private:
    Map map;
    Game_Object* player;
    std::vector<Game_Object*> game_objects;
    float time;
};

#endif // GAME
