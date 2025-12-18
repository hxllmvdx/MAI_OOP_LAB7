#pragma once

#include "NPC.h"
#include "Visitor.h"
#include <memory>
#include <mutex>
#include <queue>
#include <vector>

class DungeonEditor;

struct FightTask {
  std::shared_ptr<NPC> attacker;
  std::shared_ptr<NPC> defender;
};

class BattleVisitor : public Visitor {
private:
  std::vector<std::shared_ptr<NPC>> &_npcs_ref;
  int _distance;
  std::queue<FightTask> &_fight_queue;
  std::mutex &_queue_mutex;
  std::mutex &_cout_mutex;

public:
  virtual ~BattleVisitor() = default;

  BattleVisitor(std::vector<std::shared_ptr<NPC>> &npcs_ref, int distance,
                std::queue<FightTask> &fight_queue, std::mutex &queue_mutex,
                std::mutex &cout_mutex);

  void visit(Rogue &r) override;
  void visit(Knight &k) override;
  void visit(Elf &e) override;

  bool can_kill(HeroClass attacker, HeroClass defender) const;
  int calculate_distance(int x1, int y1, int x2, int y2) const;
};
