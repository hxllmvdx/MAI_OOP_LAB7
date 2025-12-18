#include "../include/DungeonEditor.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

void DungeonEditor::log_event(std::string const &message) const {
  notify_observers(message);
}

DungeonEditor::DungeonEditor() { factory = std::make_unique<NPCFactory>(); }

void DungeonEditor::add_npc(HeroClass type, std::string const &name, int x,
                            int y) {
  std::unique_lock<std::shared_mutex> lock(npcs_mutex);

  if (x < 0 || x > 100 || y < 0 || y > 100) {
    std::cerr << "Error: Coordinates (" << x << ", " << y
              << ") are out of range [0, 100]. NPC not added." << std::endl;
    return;
  }

  bool name_exists = std::any_of(npcs.begin(), npcs.end(),
                                 [&name](const std::shared_ptr<NPC> &npc) {
                                   return npc->get_name() == name;
                                 });

  if (name_exists) {
    std::cerr << "Error: NPC with name '" << name
              << "' already exists. NPC not added." << std::endl;
    return;
  }

  npcs.push_back(factory->create(type, name, x, y));
}

void DungeonEditor::generate_random_npcs(int count) {
  std::unique_lock<std::shared_mutex> lock(npcs_mutex);

  std::random_device rd;
  std::mt19937 gen(rd());

  const int GRID_SIZE = 10;
  const int GRID_CELLS = 100 / GRID_SIZE;
  int npcs_per_cell = count / (GRID_CELLS * GRID_CELLS) + 1;

  for (int gy = 0; gy < GRID_CELLS; ++gy) {
    for (int gx = 0; gx < GRID_CELLS; ++gx) {
      for (int n = 0;
           n < npcs_per_cell && npcs.size() < static_cast<size_t>(count); ++n) {
        HeroClass type = static_cast<HeroClass>(gen() % 3);
        int x = gx * GRID_SIZE + (gen() % GRID_SIZE);
        int y = gy * GRID_SIZE + (gen() % GRID_SIZE);

        std::string name;
        bool name_exists;
        int attempt = 0;

        do {
          name_exists = false;
          name = "NPC_" + std::to_string(gy * GRID_CELLS + gx) + "_" +
                 std::to_string(n) + "_" + std::to_string(gen() % 1000);

          for (const auto &npc : npcs) {
            if (npc->get_name() == name) {
              name_exists = true;
              break;
            }
          }
          attempt++;
        } while (name_exists && attempt < 10);

        if (!name_exists) {
          npcs.push_back(factory->create(type, name, x, y));
        }
      }
    }
  }

  while (npcs.size() < static_cast<size_t>(count)) {
    HeroClass type = static_cast<HeroClass>(gen() % 3);
    int x = gen() % 100;
    int y = gen() % 100;
    std::string name = "NPC_" + std::to_string(npcs.size()) + "_" +
                       std::to_string(gen() % 1000);

    npcs.push_back(factory->create(type, name, x, y));
  }

  std::cout << "Generated " << npcs.size() << " random NPCs" << std::endl;
}

void DungeonEditor::load_from_file(std::string const &filename) {
  std::unique_lock<std::shared_mutex> lock(npcs_mutex);

  std::ifstream stream(filename);

  if (!stream.is_open()) {
    throw std::ios_base::failure("Failed to open file: " + filename);
  }

  std::string line;
  while (std::getline(stream, line)) {
    try {
      auto loaded_npc = factory->load(line);

      int x = loaded_npc->get_x();
      int y = loaded_npc->get_y();
      if (x < 0 || x > 100 || y < 0 || y > 100) {
        std::cerr << "Warning: NPC from line '" << line
                  << "' has invalid coordinates (" << x << ", " << y
                  << "). Skipping." << std::endl;
        continue;
      }

      std::string const &new_name = loaded_npc->get_name();
      bool name_exists =
          std::any_of(npcs.begin(), npcs.end(),
                      [&new_name](const std::shared_ptr<NPC> &npc) {
                        return npc->get_name() == new_name;
                      });

      if (name_exists) {
        std::cerr << "Warning: NPC with name '" << new_name << "' from line '"
                  << line << "' already exists in editor. Skipping."
                  << std::endl;
        continue;
      }

      npcs.push_back(std::move(loaded_npc));

    } catch (const std::exception &e) {
      std::cerr << "Warning: Failed to load NPC from line '" << line
                << "': " << e.what() << " Skipping." << std::endl;
    }
  }
  stream.close();
}

void DungeonEditor::save_to_file(std::string const &filename) const {
  std::shared_lock<std::shared_mutex> lock(npcs_mutex);

  std::ofstream stream(filename);

  if (!stream.is_open()) {
    throw std::ios_base::failure("Failed to open file: " + filename);
  }

  for (size_t i = 0; i < npcs.size(); ++i) {
    if (npcs[i]->is_alive()) {
      stream << hero_class_str_arr[npcs[i]->get_type()] + " " +
                    npcs[i]->get_name() + " "
             << npcs[i]->get_x() << " " << npcs[i]->get_y() << std::endl;
    }
  }
}

void DungeonEditor::print_npcs() const {
  std::shared_lock<std::shared_mutex> lock(npcs_mutex);

  std::cout << "Alive NPCs:" << std::endl
            << "=======================" << std::endl;

  for (size_t i = 0; i < npcs.size(); ++i) {
    if (npcs[i]->is_alive()) {
      std::cout << hero_class_str_arr[npcs[i]->get_type()] + " " +
                       npcs[i]->get_name() + " "
                << npcs[i]->get_x() << " " << npcs[i]->get_y() << std::endl;
    }
  }

  std::cout << "=======================" << std::endl;
}

void DungeonEditor::print_npcs_stats() const {
  std::shared_lock<std::shared_mutex> lock(npcs_mutex);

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
  std::cout << "Живых: " << alive << " (Мертвых: " << (total - alive) << ")"
            << std::endl;
  std::cout << "Рыцарей: " << knights << std::endl;
  std::cout << "Разбойников: " << rogues << std::endl;
  std::cout << "Эльфов: " << elves << std::endl;
}

void DungeonEditor::remove_dead_npcs() {
  npcs.erase(std::remove_if(npcs.begin(), npcs.end(),
                            [](std::shared_ptr<NPC> const &npc_ptr) {
                              return !npc_ptr->is_alive();
                            }),
             npcs.end());
}

void DungeonEditor::attach(std::shared_ptr<Observer> observer) {
  observers.push_back(observer);
}

void DungeonEditor::detach(std::shared_ptr<Observer> observer) {
  auto new_end = std::remove(observers.begin(), observers.end(), observer);

  observers.erase(new_end, observers.end());
}

void DungeonEditor::notify_observers(std::string const &message) const {
  for (auto obs : observers) {
    obs->update(message);
  }
}

std::vector<std::shared_ptr<NPC>> &DungeonEditor::get_npcs_ref() {
  return npcs;
}
