#if !defined(HAJSCORE)
#define HAJSCORE

#include <SFML/Graphics.hpp>
#include "State.h"
#include <string>
#include <vector>
#include <tuple>

class Hajscore : public State
{
public:
    Hajscore();
    Hajscore(std::string, int);
    ~Hajscore() = default;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<std::shared_ptr<State>>&) override;
    std::string new_name_screen(int, int, sf::RenderWindow&);
    void load_data();
    void load_text();
    void save_data();
private:
    std::vector<std::tuple<std::string, int>> hajscores;
    sf::Font font;
    sf::Text score_text;
    int incoming_score;
    std::string new_name;
};

#endif // HAJSCORE