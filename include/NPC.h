#pragma once

#include <mutex>
#include <string>

class Visitor;

enum {
  ROGUE,
  ELF,
  KNIGHT,
} typedef HeroClass;

std::string const hero_class_str_arr[]{"ROGUE", "ELF", "KNIGHT"};

class NPC {
protected:
  std::string _name;
  int _x;
  int _y;
  HeroClass _type;
  bool _status;
  mutable std::mutex _mutex;

public:
  NPC(std::string const &name, int x, int y, HeroClass type);

  virtual ~NPC() = default;

  std::string get_name() const;
  int get_x() const;
  int get_y() const;
  void kill();
  bool is_alive() const;
  HeroClass get_type() const;
  void move_random();
  void set_position(int x, int y);
  int roll_dice() const;
  std::unique_lock<std::mutex> lock() const;

  virtual void accept(Visitor &visitor) = 0;
  virtual int get_move_distance() const = 0;
  virtual int get_kill_distance() const = 0;
};
