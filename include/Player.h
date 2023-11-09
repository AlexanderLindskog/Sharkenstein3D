#include "Mortal.h"

#if !defined(Player)
#define Player

//sf::Sprite
class Player : public Mortal
{
public:
    void update(float) override;
    bool collides(Game_Object) override;
    void collision() override;

    void update_weapon();
    void use_weapon();
private:
    Weapon weapon;
};

#endif