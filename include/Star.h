#ifndef STAR_H
#define STAR_H

#include "Static.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Star : public Static
{
public:
    Star(double const, double const, std::string const&, double const&);
    ~Star() = default;

    void handle_collision(Game_Object*, std::vector<std::shared_ptr<Game_Object>> &) override;
private:

};

#endif