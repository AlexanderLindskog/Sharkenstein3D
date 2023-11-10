#if !defined(STATE)
#define STATE

#include <SFML/Graphics.hpp>

class State
{
public:
    State() = default;
    virtual ~State() = default;
    
    virtual void handle(sf::Event) = 0;
    virtual void update(sf::Time) = 0;
    virtual void render(sf::RenderWindow&) = 0;
};


#endif // STATE
