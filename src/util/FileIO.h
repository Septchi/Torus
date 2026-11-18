#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace FileIO {
std::string ReadText(const std::string &path);
// Reads a binary file into memory. Returns empty on failure.
std::vector<uint8_t> ReadBinary(const std::string &path);

// Returns the directory containing the running executable.
std::string ExecutableDir();

std::string ResolveAssetPath(const std::string &relative);
} // namespace FileIO
