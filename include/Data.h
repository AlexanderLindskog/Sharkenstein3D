#if !defined(DATA)
#define DATA

#include <string>
#include <SFML/Audio.hpp>

//Definerar Data här. Kanske finns bättre sätt, men näee orkar fan inte!

struct Data
{
    std::map<std::string, sf::Texture> textures;
    std::map<std::string, std::map<std::string, float>> stats;
    std::map<std::string, sf::SoundBuffer> sounds;
    sf::Vector2f boss_spawn;
    int stars;
};

struct Data_desc
{
    std::string texture_string;
    std::string data_string;
};

#endif // DATA
