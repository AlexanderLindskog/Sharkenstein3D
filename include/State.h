#if !defined(STATE)
#define STATE

#include <SFML/Graphics.hpp>
#include <string>
#include <stack>

class State
{
public:
    State() = default;
    ~State() = default;
    
    virtual void handle(sf::Event) = 0;
    virtual void update(sf::Time) = 0;
    virtual void render(sf::RenderWindow&) = 0;
    virtual void get_next_state(std::stack<State*>&) = 0;

    //std::stack<State> states;
};


#endif // STATE
