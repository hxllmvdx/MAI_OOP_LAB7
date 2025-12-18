#pragma once

#include "NPC.h"
#include <memory>

class NPCFactory {
public:
  virtual ~NPCFactory() = default;

  std::shared_ptr<NPC> create(HeroClass type, std::string const &name, int x,
                              int y);
  std::shared_ptr<NPC> load(std::string const &line);
};
