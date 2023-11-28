#if !defined(DATA)
#define DATA

//Definerar Data här. Kanske finns bättre sätt, men näee orkar fan inte!

struct Data
{
    std::map<std::string, sf::Texture> textures;
    std::map<std::string, std::map<std::string, float>> stats;
};

#endif // DATA
