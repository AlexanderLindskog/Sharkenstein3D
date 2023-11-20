#if !defined(WEAPON)
#define WEAPON

#include <vector>
#include <stack>

#include "Game_Object.h"
#include "Dynamic.h"

class Weapon : public Dynamic
{
public:
    Weapon(Game_Object* const, std::string const&);

    virtual void use(Game_Object* const, std::vector<Game_Object*>&) = 0;
protected:
};

#endif