
#pragma once
#include <iostream>
#include  <opencv2/core.hpp>


class IFrameSource {
public:
    virtual ~IFrameSource() = default;
    virtual bool open() = 0;                 // 打开来源
    virtual bool grab(cv::Mat& frame) = 0;   // 取下一帧，取到 true / 没了 false
    virtual void close() = 0;                // 关闭
    virtual std::string name() const = 0;    // "File" / "Video"
};

