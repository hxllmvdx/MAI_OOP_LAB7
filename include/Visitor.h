#pragma once

class Knight;
class Rogue;
class Elf;

class Visitor {
public:
  virtual ~Visitor() = default;

  virtual void visit(Knight &k) = 0;
  virtual void visit(Rogue &r) = 0;
  virtual void visit(Elf &e) = 0;
};
