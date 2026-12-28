#pragma once
#include <string>
#include <cstddef>

class Config
{
public:
    bool load(const std::string &path);

    double      mmPerPx()      const { return mmPerPx_; }
    double      stdShortMm()   const { return stdShortMm_; }
    double      tolMm()        const { return tolMm_; }
    size_t      queueCapacity()const { return queueCapacity_; }
    std::string sourcePath()   const { return sourcePath_; }
    bool        sourceLoop()   const { return sourceLoop_; }

private:
    double      mmPerPx_       = 0.1;
    double      stdShortMm_    = 54.0;
    double      tolMm_         = 2.0;
    size_t      queueCapacity_ = 5;
    std::string sourcePath_;
    bool        sourceLoop_    = true;
};
