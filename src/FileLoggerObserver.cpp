#include "../include/FileLoggerObserver.h"
#include <ios>

FileLoggerObserver::~FileLoggerObserver() { _stream.close(); }

FileLoggerObserver::FileLoggerObserver(std::string const &filename)
    : _filename(filename) {
  _stream.open(filename);
  if (!_stream.is_open()) {
    throw std::ios_base::failure("Failed to open file: " + _filename);
  }
}

void FileLoggerObserver::update(std::string const &message) {
  if (!_stream.is_open()) {
    throw std::ios_base::failure("Failed to write to log: " + _filename);
  }

  _stream << message << std::endl;
}
