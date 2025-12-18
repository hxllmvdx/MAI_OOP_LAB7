#pragma once

#include "Observer.h"
#include <fstream>

class FileLoggerObserver : public Observer {
private:
  std::string _filename;
  std::ofstream _stream;

public:
  virtual ~FileLoggerObserver();

  FileLoggerObserver(std::string const &filename);

  void update(std::string const &message) override;
};
