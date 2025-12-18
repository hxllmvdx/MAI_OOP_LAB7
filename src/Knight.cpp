#include "../include/Knight.h"

Knight::Knight(std::string const &name, int x, int y)
    : NPC(name, x, y, KNIGHT) {}

void Knight::accept(Visitor &visitor) { visitor.visit(*this); }
