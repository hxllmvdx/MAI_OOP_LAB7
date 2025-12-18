#include "../include/NPCFactory.h"
#include "../include/Elf.h"
#include "../include/Knight.h"
#include "../include/Rogue.h"
#include <memory>
#include <sstream>

std::shared_ptr<NPC> NPCFactory::create(HeroClass type, std::string const &name,
                                        int x, int y) {
  switch (type) {
  case KNIGHT:
    return std::make_shared<Knight>(name, x, y);

  case ELF:
    return std::make_shared<Elf>(name, x, y);

  case ROGUE:
    return std::make_shared<Rogue>(name, x, y);

  default:
    throw std::invalid_argument("Unknown NPC type");
  }
}

std::shared_ptr<NPC> NPCFactory::load(std::string const &line) {
  std::istringstream iss(line);
  std::string name, type_str;
  int x, y;
  HeroClass type;

  if (!(iss >> type_str >> name >> x >> y)) {
    throw std::runtime_error("Failed to parse NPC data from line: " + line);
  }

  if (type_str == "ELF") {
    type = ELF;
  } else if (type_str == "KNIGHT") {
    type = KNIGHT;
  } else if (type_str == "ROGUE") {
    type = ROGUE;
  } else {
    throw std::invalid_argument("Unknown NPC-class name: " + type_str);
  }

  return create(type, name, x, y);
}
