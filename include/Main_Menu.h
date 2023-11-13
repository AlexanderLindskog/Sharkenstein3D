#if !defined(MAIN_MENU)
#define MAIN_MENU

#include <SFML/Graphics.hpp>

#include "Button.h"
#include "State.h"

class Main_Menu : public State
{
public:
    Main_Menu();
    ~Main_Menu();
    Main_Menu(Main_Menu const&) = delete;
    Main_Menu& operator=(Main_Menu const&) = delete;

    void handle(sf::Event const&) override;
    void update(sf::Time const&) override;
    void render(sf::RenderTarget&) override;
private:
    Button button;
};

#endif // MAIN_MENU
