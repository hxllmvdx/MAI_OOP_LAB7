#include "../include/Elf.h"

Elf::Elf(std::string const &name, int x, int y) : NPC(name, x, y, ELF) {}

void Elf::accept(Visitor &visitor) { visitor.visit(*this); }
