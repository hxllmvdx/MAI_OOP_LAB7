#include "../include/Rogue.h"

Rogue::Rogue(std::string const &name, int x, int y) : NPC(name, x, y, ROGUE) {}

void Rogue::accept(Visitor &visitor) { visitor.visit(*this); }
