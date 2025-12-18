#include "../include/GameManager.h"
#include <chrono>
#include <iomanip>
#include <iostream>

GameManager::GameManager(DungeonEditor &editor) : editor(editor) {}

GameManager::~GameManager() { stop(); }

void GameManager::start() {
  game_running = true;

  movement_thread = std::thread([this]() { movement_worker(); });
  fight_thread = std::thread([this]() { fight_worker(); });
  print_thread = std::thread([this]() { print_worker(); });
}

void GameManager::stop() {
  game_running = false;

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    fight_cv.notify_all();
  }

  if (movement_thread.joinable())
    movement_thread.join();
  if (fight_thread.joinable())
    fight_thread.join();
  if (print_thread.joinable())
    print_thread.join();
}

void GameManager::run_for_seconds(int seconds) {
  start();
  std::this_thread::sleep_for(std::chrono::seconds(seconds));
  stop();
}

void GameManager::movement_worker() {
  while (game_running) {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    {
      std::shared_lock<std::shared_mutex> lock(npc_mutex);
      auto &npcs = editor.get_npcs_ref();

      for (auto &npc : npcs) {
        if (npc->is_alive()) {
          npc->move_random();
        }
      }
    }

    check_fights();
  }
}

void GameManager::check_fights() {
  std::shared_lock<std::shared_mutex> lock(npc_mutex);
  auto &npcs = editor.get_npcs_ref();

  BattleVisitor bv(npcs, 100, fight_queue, queue_mutex, cout_mutex);

  for (auto &npc : npcs) {
    if (npc->is_alive()) {
      npc->accept(bv);
    }
  }

  if (!fight_queue.empty()) {
    std::lock_guard<std::mutex> qlock(queue_mutex);
    fight_cv.notify_one();
  }
}

void GameManager::fight_worker() {
  while (game_running) {
    FightTask task;

    {
      std::unique_lock<std::mutex> lock(queue_mutex);
      fight_cv.wait(lock,
                    [this]() { return !fight_queue.empty() || !game_running; });

      if (!game_running && fight_queue.empty())
        break;

      if (!fight_queue.empty()) {
        task = fight_queue.front();
        fight_queue.pop();
      }
    }

    if (task.attacker && task.defender) {
      if (!task.attacker->is_alive() || !task.defender->is_alive())
        continue;

      int attack_power = task.attacker->roll_dice();
      int defense_power = task.defender->roll_dice();

      {
        std::lock_guard<std::mutex> cout_lock(cout_mutex);
        std::cout << "FIGHT: " << hero_class_str_arr[task.attacker->get_type()]
                  << " " << task.attacker->get_name()
                  << " (Attack: " << attack_power << ") vs "
                  << hero_class_str_arr[task.defender->get_type()] << " "
                  << task.defender->get_name() << " (Defense: " << defense_power
                  << ")" << std::endl;
      }

      if (attack_power > defense_power) {
        task.defender->kill();

        {
          std::lock_guard<std::mutex> cout_lock(cout_mutex);
          std::cout << "KILL: " << hero_class_str_arr[task.attacker->get_type()]
                    << " " << task.attacker->get_name() << " killed "
                    << hero_class_str_arr[task.defender->get_type()] << " "
                    << task.defender->get_name() << std::endl;
        }

        editor.log_event(hero_class_str_arr[task.attacker->get_type()] + " " +
                         task.attacker->get_name() + " killed " +
                         hero_class_str_arr[task.defender->get_type()] + " " +
                         task.defender->get_name());
      } else {
        {
          std::lock_guard<std::mutex> cout_lock(cout_mutex);
          std::cout << "DEFENSE: "
                    << hero_class_str_arr[task.defender->get_type()] << " "
                    << task.defender->get_name() << " survived attack from "
                    << hero_class_str_arr[task.attacker->get_type()] << " "
                    << task.attacker->get_name() << std::endl;
        }
      }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}

void GameManager::print_worker() {
  const int MAP_SIZE = 100;

  while (game_running) {
    std::this_thread::sleep_for(std::chrono::seconds(1));

    if (!game_running)
      break;

    const int GRID_SIZE = 10;
    const int GRID_CELLS = MAP_SIZE / GRID_SIZE;

    std::vector<std::vector<int>> grid(GRID_CELLS,
                                       std::vector<int>(GRID_CELLS, 0));
    std::vector<std::vector<char>> grid_symbols(
        GRID_CELLS, std::vector<char>(GRID_CELLS, '.'));

    {
      std::shared_lock<std::shared_mutex> lock(npc_mutex);
      auto &npcs = editor.get_npcs_ref();

      for (const auto &npc : npcs) {
        if (npc->is_alive()) {
          int grid_x = npc->get_x() / GRID_SIZE;
          int grid_y = npc->get_y() / GRID_SIZE;

          if (grid_x >= 0 && grid_x < GRID_CELLS && grid_y >= 0 &&
              grid_y < GRID_CELLS) {
            grid[grid_y][grid_x]++;

            if (grid_symbols[grid_y][grid_x] == '.') {
              switch (npc->get_type()) {
              case KNIGHT:
                grid_symbols[grid_y][grid_x] = 'K';
                break;
              case ROGUE:
                grid_symbols[grid_y][grid_x] = 'R';
                break;
              case ELF:
                grid_symbols[grid_y][grid_x] = 'E';
                break;
              }
            } else if (grid[grid_y][grid_x] > 1) {
              grid_symbols[grid_y][grid_x] =
                  '0' + std::min(grid[grid_y][grid_x], 9);
            }
          }
        }
      }
    }

    {
      std::lock_guard<std::mutex> cout_lock(cout_mutex);
      std::cout << "\n=== Карта (100x100) - масштаб 10:1 ===" << std::endl;
      std::cout << "K - Рыцарь, R - Разбойник, E - Эльф, цифра - количество, . "
                   "- пусто"
                << std::endl
                << std::endl;

      std::cout << "    ";
      for (int x = 0; x < GRID_CELLS; ++x) {
        std::cout << std::setw(2) << x * GRID_SIZE << " ";
      }
      std::cout << std::endl;

      for (int y = 0; y < GRID_CELLS; ++y) {
        std::cout << std::setw(3) << y * GRID_SIZE << " ";
        for (int x = 0; x < GRID_CELLS; ++x) {
          std::cout << grid_symbols[y][x] << "  ";
        }
        std::cout << std::endl;
      }

      std::cout << "\n=== Статистика ===" << std::endl;

      {
        std::shared_lock<std::shared_mutex> lock(npc_mutex);
        auto &npcs = editor.get_npcs_ref();

        int total = npcs.size();
        int alive = 0;
        int knights = 0, rogues = 0, elves = 0;

        for (const auto &npc : npcs) {
          if (npc->is_alive()) {
            alive++;
            switch (npc->get_type()) {
            case KNIGHT:
              knights++;
              break;
            case ROGUE:
              rogues++;
              break;
            case ELF:
              elves++;
              break;
            }
          }
        }

        std::cout << "Всего NPC: " << total << std::endl;
        std::cout << "Живых: " << alive << " (Мертвых: " << (total - alive)
                  << ")" << std::endl;
        std::cout << "Рыцарей: " << knights << std::endl;
        std::cout << "Разбойников: " << rogues << std::endl;
        std::cout << "Эльфов: " << elves << std::endl;
      }

      std::cout << "Очередь боев: " << fight_queue.size() << std::endl;
      std::cout << "==================" << std::endl;
    }
  }
}
