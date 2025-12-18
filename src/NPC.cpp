#include "../include/NPC.h"
#include <algorithm>
#include <random>

NPC::NPC(std::string const &name, int x, int y, HeroClass type)
    : _name(name), _x(x), _y(y), _type(type), _status(true) {}

std::string NPC::get_name() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _name;
}

int NPC::get_x() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _x;
}

int NPC::get_y() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _y;
}

void NPC::set_position(int x, int y) {
  std::lock_guard<std::mutex> lock(_mutex);
  _x = x;
  _y = y;
}

void NPC::kill() {
  std::lock_guard<std::mutex> lock(_mutex);
  _status = false;
}

bool NPC::is_alive() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _status;
}

HeroClass NPC::get_type() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _type;
}

void NPC::move_random() {
  if (!is_alive())
    return;

  std::lock_guard<std::mutex> lock(_mutex);

  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> move_dist(1, 3); // Меньший шаг

  int move_x = 0, move_y = 0;

  if (gen() % 2 == 0) {
    std::uniform_int_distribution<> dir_dist(-1, 1);
    move_x = dir_dist(gen) * move_dist(gen);
  }

  if (gen() % 2 == 0) {
    std::uniform_int_distribution<> dir_dist(-1, 1);
    move_y = dir_dist(gen) * move_dist(gen);
  }

  int new_x = _x + move_x;
  int new_y = _y + move_y;

  new_x = std::max(0, std::min(99, new_x));
  new_y = std::max(0, std::min(99, new_y));

  _x = new_x;
  _y = new_y;
}

int NPC::roll_dice() const {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> dist(1, 6);
  return dist(gen);
}

std::unique_lock<std::mutex> NPC::lock() const {
  return std::unique_lock<std::mutex>(_mutex);
}
