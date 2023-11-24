#if !defined(POWER_UP)
#define POWER_UP

#include "Static.h"

class Power_Up : public Static
{
public:
    Power_Up(double const, double const, std::string const&, double const&);
    ~Power_Up() = default;

    virtual void handle_collision(Game_Object*, std::vector<Game_Object*> &) override;
protected:

};

#endif