#pragma once

#include "NPC.h"
#include "Visitor.h"

class Knight : public NPC {
public:
  virtual ~Knight() = default;

  Knight(std::string const &name, int x, int y);

  void accept(Visitor &visitor) override;
  int get_move_distance() const override { return 30; }
  int get_kill_distance() const override { return 10; }
};
