// src/util/Log.cpp
#include "util/Log.h"
#include <iostream>

namespace Log {

void Info(std::string_view message) {
  std::cout << "[INFO] " << message << '\n';
}

void Warn(std::string_view message) {
  std::cerr << "[WARN] " << message << '\n';
}

void Error(std::string_view message) {
  std::cerr << "[ERROR] " << message << '\n';
}

} // namespace Log
