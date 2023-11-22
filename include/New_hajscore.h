#if !defined(NHAJSCORE)
#define NHAJSCORE

#include <SFML/Graphics.hpp>
#include "State.h"
#include <string>
#include <vector>
#include <tuple>

class New_hajscore : public State
{
public:
    New_hajscore();
    New_hajscore(int const);
    ~New_hajscore() = default;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<State*>&) override;
    void load_data();
    void load_text();
private:
    bool input_text_bool;
    std::string input_text;
    std::vector<std::tuple<std::string, std::string>> hajscores;
    sf::Font font;
    sf::Text score_text;
    int incoming_score;
    bool new_name_bool;
    std::string new_name;
    bool saved;
    bool next_state;
};

#endif // NHAJSCORE