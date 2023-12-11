#if !defined(MAIN_MENU)
#define MAIN_MENU

#include <SFML/Graphics.hpp>

#include "Button.h"
#include "State.h"

class Main_Menu : public State
{
public:
    Main_Menu();
    ~Main_Menu() = default;

    void handle(sf::Event const&) override;
    void update(sf::RenderWindow&, sf::Time const&) override;
    void render(sf::RenderWindow&) override;
    void get_next_state(std::stack<std::shared_ptr<State>>&) override;
private:
    sf::View view;
    Button game;
    Button haj_score;
    sf::Font font;
    sf::Text description;
    void set_up_text();
    
};

#endif // MAIN_MENU
