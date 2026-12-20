#pragma once
#include <iostream>
#include <opencv2/core.hpp>
#include <string>

class Calibration
{
public:
    bool load(const std::string & ymlPath);
    cv::Mat undistort(const cv::Mat& src);      // 懒初始化 map，之后复用
    double mmPerPx() const { return mmPerPx_; }
    void   setMmPerPx(double v) { mmPerPx_ = v; }
private:

    cv::Mat K_,dist_;//内参和畸变系数
    cv::Mat map1_,map2_;//表
    cv::Size cachedSize_;//图的大小不变表就不变
    double   mmPerPx_ = 1.0;//当量,这里先默认
    bool     loaded_ = false;//是否加载成功
};
