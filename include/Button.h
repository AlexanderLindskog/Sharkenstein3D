#if !defined(BUTTON)
#define BUTTON

#include <SFML/Graphics.hpp>

class Button
{
public:
    Button(sf::Vector2f, sf::Vector2f, std::string);
    
    void render(sf::RenderWindow&) const;
    void handle_click(sf::Vector2f const&);
    bool is_pressed();
private:
    sf::Texture texture;
    sf::RectangleShape sprite;
    bool pressed;
};

#endif // BUTTON
