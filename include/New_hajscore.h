#if !defined(NHAJSCORE)
#define NHAJSCORE

#include <SFML/Graphics.hpp>
#include "State.h"
#include <string>

class New_hajscore : public State
{
public:
    New_hajscore(int const);
    ~New_hajscore() = default;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<std::shared_ptr<State>>&) override;
    void load_text();
private:
    std::string input_text;
    sf::Font font;
    sf::Text score_text;
    int incoming_score;
    std::string new_name;
};

#endif // NHAJSCORE