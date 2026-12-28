#include "Config.h"
#include <fstream>

bool Config::load(const std::string& path)
{
    std::ifstream in(path);
    if (!in.is_open()) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;   // 跳过空行和注释

        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;         // 没有 = 的野行，跳过

        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);

        if      (key == "mmPerPx")      mmPerPx_      = std::stod(val);
        else if (key == "stdShortMm")   stdShortMm_   = std::stod(val);
        else if (key == "tolMm")        tolMm_        = std::stod(val);
        else if (key == "queueCapacity")queueCapacity_= (size_t)std::stoi(val);
        else if (key == "sourcePath")   sourcePath_   = val;
        else if (key == "sourceLoop")   sourceLoop_   = (val == "1" || val == "true");
    }
    return true;
}
