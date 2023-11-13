#if !defined(HAJSCORE)
#define HAJSCORE

#include <SFML/Graphics.hpp>
#include "State.h"

class Hajscore : public State
{
public:
    Hajscore();
    ~Hajscore();

    void handle(sf::Event) override;
    void update(sf::Time) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<State*>&) override;
};




#endif // HAJSCORE