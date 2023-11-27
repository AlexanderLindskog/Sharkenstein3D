#if !defined(POWER_UP)
#define POWER_UP

#include "Static.h"

class Power_Up : public Static
{
public:
    Power_Up(float const, float const, std::string const&, float const&);
    ~Power_Up() = default;

    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
protected:

};

#endif