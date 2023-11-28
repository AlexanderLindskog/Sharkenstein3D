#if !defined(HUD)
#define HUD

#include <SFML/Graphics.hpp>
#include "Game.h"
#include <string>


class Hud
{
public:
    Hud(std::string texture);
    void render_hud(sf::RenderWindow& window, sf::Clock& clock);

private:

};

#endif // HUD
