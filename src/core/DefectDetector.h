#pragma once
#include "DetectResult.h"
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>
class DefectDetector
{
public:
    explicit DefectDetector(double mmPerPx, double stdShortMm = 54.0, double tolMm = 2.0);
    DetectResult detect(const cv::Mat &frame)const;
private:
    double mmPerPx_;   // 像素→毫米换算系数（银行卡那套是 0.0895）
    double stdShortMm_;
    double tolMm_;
};
