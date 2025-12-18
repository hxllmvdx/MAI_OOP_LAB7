#include "../include/ConsoleLoggerObserver.h"
#include <iostream>

void ConsoleLoggerObserver::update(std::string const &message) {
  std::cout << message << std::endl;
}
