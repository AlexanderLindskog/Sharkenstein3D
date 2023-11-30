#ifndef STAR_H
#define STAR_H

#include "Static.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Star : public Static
{
public:
    Star(float const, float const, Data&, Data_desc const&, float const& = 0);
    ~Star() = default;

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
    std::string get_type_name() override;
private:

};

#endif