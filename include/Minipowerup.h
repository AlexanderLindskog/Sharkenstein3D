#if !defined(MINIPOWERUP)
#define MINIPOWERUP

#include "Power_Up.h"
#include "Data.h"

class Minipowerup : public Power_Up
{
public:
    Minipowerup(float const, float const, Data&, Data_desc const&, float const&);
    ~Minipowerup() = default;

    virtual std::string get_type_name() override;
protected:

};

#endif