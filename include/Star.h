#ifndef STAR_H
#define STAR_H

#include "Static.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Star : public Static
{
public:
    Star(float const, float const, std::string const&, float const&);
    ~Star() = default;

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
private:

};

#endif