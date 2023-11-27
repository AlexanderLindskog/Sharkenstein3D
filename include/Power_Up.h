#if !defined(POWER_UP)
#define POWER_UP

#include "Static.h"
#include "Data.h"

class Power_Up : public Static
{
public:
    Power_Up(double const, double const, Data&, double const&);
    ~Power_Up() = default;

    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
protected:

};

#endif