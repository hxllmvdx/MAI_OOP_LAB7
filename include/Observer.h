#pragma once

#include <string>

class Observer {
public:
  virtual ~Observer() = default;

  virtual void update(std::string const &message) = 0;
};
