#pragma once
#include "IFrameSource.h"
#include <chrono>

class MockSource:public IFrameSource
{
public:
    explicit MockSource(double fps = 30.0, int width = 700, int height = 1000);
    virtual bool open()override;                // 打开来源
    virtual bool grab(cv::Mat& frame) override;   // 取下一帧，取到 true / 没了 false
    virtual void close() override;               // 关闭
    virtual std::string name() const override;   // "File" / "Video"

private:
    double fps_;
    int width_;
    int height_;
    cv::Mat base_;
    std::chrono::steady_clock::time_point next_{};
};
