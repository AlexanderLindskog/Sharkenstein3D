#if !defined(GAME_OBJECT)
#define GAME_OBJECT

#include "SFML/Graphics.hpp"

class Game_Object
{
public:
    Game_Object();
    virtual ~Game_Object() = default;
    
    virtual void update(float);
    virtual bool collides(Game_Object);
    virtual void collision();
protected:
    double x_pos;
    double y_pos;
    sf::Sprite sprite;
    sf::Texture texture;
};

#endif // GAME_OBJECT
