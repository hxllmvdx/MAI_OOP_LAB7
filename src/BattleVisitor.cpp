#include "../include/BattleVisitor.h"
#include "../include/Elf.h"
#include "../include/Knight.h"
#include "../include/Rogue.h"
#include <cmath>
#include <iostream>

BattleVisitor::BattleVisitor(std::vector<std::shared_ptr<NPC>> &npcs_ref,
                             int distance, std::queue<FightTask> &fight_queue,
                             std::mutex &queue_mutex, std::mutex &cout_mutex)
    : _npcs_ref(npcs_ref), _distance(distance), _fight_queue(fight_queue),
      _queue_mutex(queue_mutex), _cout_mutex(cout_mutex) {}

int BattleVisitor::calculate_distance(int x1, int y1, int x2, int y2) const {
  int dx = x1 - x2;
  int dy = y1 - y2;
  return static_cast<int>(std::sqrt(dx * dx + dy * dy));
}

bool BattleVisitor::can_kill(HeroClass attacker, HeroClass defender) const {
  // Кто кого может убивать (циклическая зависимость)
  if (attacker == KNIGHT && defender == ROGUE)
    return true;
  if (attacker == ROGUE && defender == ELF)
    return true;
  if (attacker == ELF && defender == KNIGHT)
    return true;
  return false;
}

void BattleVisitor::visit(Knight &k) {
  if (!k.is_alive())
    return;

  for (size_t i = 0; i < _npcs_ref.size(); ++i) {
    if (!_npcs_ref[i]->is_alive())
      continue;
    if (_npcs_ref[i].get() == &k)
      continue;

    int cur_distance = calculate_distance(
        k.get_x(), k.get_y(), _npcs_ref[i]->get_x(), _npcs_ref[i]->get_y());

    if (cur_distance <= _distance) {
      if (can_kill(k.get_type(), _npcs_ref[i]->get_type())) {
        FightTask task;
        task.attacker = std::shared_ptr<NPC>(&k, [](NPC *) {});
        task.defender = _npcs_ref[i];

        {
          std::lock_guard<std::mutex> lock(_queue_mutex);
          _fight_queue.push(task);
        }

        {
          std::lock_guard<std::mutex> cout_lock(_cout_mutex);
          std::cout << "Knight " << k.get_name() << " found enemy "
                    << _npcs_ref[i]->get_name() << " at distance "
                    << cur_distance << std::endl;
        }

        break;
      }
    }
  }
}

void BattleVisitor::visit(Rogue &r) {
  if (!r.is_alive())
    return;

  for (size_t i = 0; i < _npcs_ref.size(); ++i) {
    if (!_npcs_ref[i]->is_alive())
      continue;
    if (_npcs_ref[i].get() == &r)
      continue;

    int cur_distance = calculate_distance(
        r.get_x(), r.get_y(), _npcs_ref[i]->get_x(), _npcs_ref[i]->get_y());

    if (cur_distance <= _distance) {
      if (can_kill(r.get_type(), _npcs_ref[i]->get_type())) {
        FightTask task;
        task.attacker = std::shared_ptr<NPC>(&r, [](NPC *) {});
        task.defender = _npcs_ref[i];

        {
          std::lock_guard<std::mutex> lock(_queue_mutex);
          _fight_queue.push(task);
        }

        {
          std::lock_guard<std::mutex> cout_lock(_cout_mutex);
          std::cout << "Rogue " << r.get_name() << " found enemy "
                    << _npcs_ref[i]->get_name() << " at distance "
                    << cur_distance << std::endl;
        }

        break;
      }
    }
  }
}

void BattleVisitor::visit(Elf &e) {
  if (!e.is_alive())
    return;

  for (size_t i = 0; i < _npcs_ref.size(); ++i) {
    if (!_npcs_ref[i]->is_alive())
      continue;
    if (_npcs_ref[i].get() == &e)
      continue;

    int cur_distance = calculate_distance(
        e.get_x(), e.get_y(), _npcs_ref[i]->get_x(), _npcs_ref[i]->get_y());

    if (cur_distance <= _distance) {
      if (can_kill(e.get_type(), _npcs_ref[i]->get_type())) {
        FightTask task;
        task.attacker = std::shared_ptr<NPC>(&e, [](NPC *) {});
        task.defender = _npcs_ref[i];

        {
          std::lock_guard<std::mutex> lock(_queue_mutex);
          _fight_queue.push(task);
        }

        {
          std::lock_guard<std::mutex> cout_lock(_cout_mutex);
          std::cout << "Elf " << e.get_name() << " found enemy "
                    << _npcs_ref[i]->get_name() << " at distance "
                    << cur_distance << std::endl;
        }

        break;
      }
    }
  }
}
