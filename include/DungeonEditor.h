#pragma once

#include "BattleVisitor.h"
#include "NPC.h"
#include "NPCFactory.h"
#include "Observer.h"
#include <memory>
#include <shared_mutex>
#include <vector>

class DungeonEditor {
private:
  std::vector<std::shared_ptr<NPC>> npcs;
  std::unique_ptr<NPCFactory> factory;
  std::vector<std::shared_ptr<Observer>> observers;
  mutable std::shared_mutex npcs_mutex;

public:
  DungeonEditor();

  virtual ~DungeonEditor() = default;

  void add_npc(HeroClass type, std::string const &name, int x, int y);
  void load_from_file(std::string const &filename);
  void save_to_file(std::string const &filename) const;
  void print_npcs() const;
  void print_npcs_stats() const;
  void attach(std::shared_ptr<Observer> observer);
  void detach(std::shared_ptr<Observer> observer);
  void notify_observers(std::string const &message) const;
  void log_event(std::string const &message) const;
  std::vector<std::shared_ptr<NPC>> &get_npcs_ref();
  void generate_random_npcs(int count);
  void remove_dead_npcs();
  std::shared_mutex &get_npcs_mutex() { return npcs_mutex; }
};
