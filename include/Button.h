#if !defined(BUTTON)
#define BUTTON

#include <SFML/Graphics.hpp>

class Button
{
public:
    Button(sf::Vector2f, sf::Vector2f);
    void render(sf::RenderTarget&);
private:
    sf::Texture texture;
    sf::RectangleShape sprite;
};

#endif // BUTTON
