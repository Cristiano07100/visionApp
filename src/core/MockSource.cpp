#include "MockSource.h"
#include <opencv2/imgproc.hpp>
#include <thread>
MockSource::MockSource(double fps, int width, int height):fps_(fps > 0 ? fps : 1.0),width_(width),height_(height)
{

}

bool MockSource::open()
{
    this->base_=cv::Mat(height_,width_,CV_8UC3,cv::Scalar(20,20,20));
    cv::rectangle(base_, cv::Rect(80, 70, 543, 861), cv::Scalar(230, 230, 230), cv::FILLED);
    next_ = std::chrono::steady_clock::now();
    return !base_.empty();
}

bool MockSource::grab(cv::Mat &frame)
{
    if (base_.empty()) return false;
    auto period = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
        std::chrono::duration<double>(1.0 / fps_));
    next_ += period;
    std::this_thread::sleep_until(next_);

    frame =base_.clone();
    return true;

}

void MockSource::close()
{
    base_.release();
}

std::string MockSource::name() const
{
      return "Mock";

}
