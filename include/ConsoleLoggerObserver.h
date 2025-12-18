#pragma once

#include "Observer.h"

class ConsoleLoggerObserver final : public Observer {
public:
  ConsoleLoggerObserver() = default;

  virtual ~ConsoleLoggerObserver() = default;

  void update(std::string const &message) override;
};
