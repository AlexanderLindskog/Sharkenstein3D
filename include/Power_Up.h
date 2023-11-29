#if !defined(POWER_UP)
#define POWER_UP

#include "Static.h"
#include "Data.h"

class Power_Up : public Static
{
public:
    Power_Up(float const, float const, Data&, Data_desc const&, float const&);
    ~Power_Up() = default;

    virtual void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    virtual std::string get_type_name() override;
protected:

};

#endif