#if !defined(BUTTON)
#define BUTTON

#include <SFML/Graphics.hpp>

class Button
{
public:
    Button(sf::Vector2f, sf::Vector2f, std::string);
    
    void render(sf::RenderWindow&) const;
    bool check_click(sf::Vector2f const&) const;
    void press();
    bool is_pressed();
private:
    sf::Texture texture;
    sf::RectangleShape sprite;
    bool pressed;
};

#endif // BUTTON
