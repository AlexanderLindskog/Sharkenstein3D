#if !defined(MAIN_MENU)
#define MAIN_MENU

#include <SFML/Graphics.hpp>
#include "Button.h"
#include "State.h"

/*  
 * The main menu of the game, from where you can start, look at highscore 
 * or learn how to play the game
 */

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
    // The button that changes the state to the main game
    Button game;

    // The button that changes the state to where you can se the previous highscores
    Button haj_score;
    Button background;
    Button credits;
    Button exit_game;
    Button description;    
};

#endif // MAIN_MENU
