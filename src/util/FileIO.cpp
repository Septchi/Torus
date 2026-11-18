#include "util/FileIO.h"

#include <SDL3/SDL.h>
#include <fstream>
#include <sstream>

#include "util/Log.h"

namespace FileIO {

std::string ReadText(const std::string &path) {
    std::ifstream in(path, std::ios::in | std::ios::binary);
    if (!in) {
        Log::Error("Failed to open file: " + path);
        return {};
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::vector<uint8_t> ReadBinary(const std::string &path) {
    std::ifstream in(path, std::ios::in | std::ios::binary);
    if (!in) {
        Log::Error("Failed to open file: " + path);
        return {};
    }
    return std::vector<uint8_t>(std::istreambuf_iterator<char>(in), {});
}

std::string ExecutableDir() {
    const char *base = SDL_GetBasePath();
    if (base == nullptr) {
        return {};
    }
    std::string result(base);
    return result;
}

std::string ResolveAssetPath(const std::string &relative) {
    if (!relative.empty() && relative[0] == '/') {
        return relative; // absolute
    }
    std::string base = ExecutableDir();
    if (base.empty()) {
        return relative;
    }
    return base + relative;
}

} // namespace FileIO
