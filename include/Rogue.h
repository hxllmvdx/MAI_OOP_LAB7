#pragma once

#include "NPC.h"
#include "Visitor.h"

class Rogue : public NPC {
public:
  virtual ~Rogue() = default;

  Rogue(std::string const &name, int x, int y);

  void accept(Visitor &visitor) override;
  int get_move_distance() const override { return 10; }
  int get_kill_distance() const override { return 10; }
};
