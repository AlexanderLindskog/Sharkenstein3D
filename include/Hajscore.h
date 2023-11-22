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
    void get_next_state(std::stack<State*>&) override;
    std::string new_name_screen(int, int, sf::RenderWindow&);
    void load_data();
    void load_text();
    void save_data();
private:
    bool input_text_bool;
    std::string input_text;
    std::vector<std::tuple<std::string, int>> hajscores;
    sf::Font font;
    sf::Text score_text;
    int incoming_score;
    bool new_name_bool;
    std::string new_name;
    bool saved;
};

#endif // HAJSCORE