#pragma once

#include "BattleVisitor.h"
#include "DungeonEditor.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <shared_mutex>
#include <thread>

class GameManager {
private:
  DungeonEditor &editor;
  std::atomic<bool> game_running{true};

  std::thread movement_thread;
  std::thread fight_thread;
  std::thread print_thread;

  std::shared_mutex npc_mutex;
  std::mutex cout_mutex;
  std::mutex queue_mutex;
  std::condition_variable fight_cv;

  std::queue<FightTask> fight_queue;

  void movement_worker();
  void fight_worker();
  void print_worker();
  void check_fights();

public:
  GameManager(DungeonEditor &editor);
  ~GameManager();

  void start();
  void stop();
  void run_for_seconds(int seconds);
};
