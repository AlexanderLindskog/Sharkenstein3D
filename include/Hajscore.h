#if !defined(HAJSCORE)
#define HAJSCORE

#include <SFML/Graphics.hpp>
#include "State.h"

class Hajscore : public State
{
public:
    Hajscore();
    ~Hajscore() = default;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<State*>&) override;
};

#endif // HAJSCORE