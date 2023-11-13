#if !defined(STATE)
#define STATE

#include <SFML/Graphics.hpp>

class State
{
public:
    State() = default;
    virtual ~State() = default;
    
    virtual void handle(sf::Event const&) = 0;
    virtual void update(sf::Time const&) = 0;
    virtual void render(sf::RenderTarget&) = 0;
};


#endif // STATE
