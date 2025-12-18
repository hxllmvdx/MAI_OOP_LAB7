#pragma once

#include "NPC.h"
#include "Visitor.h"

class Elf : public NPC {
public:
  virtual ~Elf() = default;

  Elf(std::string const &name, int x, int y);

  void accept(Visitor &visitor) override;
  int get_move_distance() const override { return 10; }
  int get_kill_distance() const override { return 50; }
};
