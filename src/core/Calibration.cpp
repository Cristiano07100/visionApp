#include "Calibration.h"
#include <opencv2/imgproc.hpp>
#include <opencv2/calib3d.hpp>

//
bool Calibration::load(const std::string &ymlPath)
{
    //1,先把文件地址用opencv的文件参数保存
    cv::FileStorage fs(ymlPath,cv::FileStorage::READ);
    if(!fs.isOpened())
        return false;
    //2,把内参和畸变系数传入成员变量
    fs["K"]>>K_;
    fs["dist"]>>dist_;
    //3,返回值并把_load赋值
    loaded_ =!K_.empty()&&!dist_.empty();
    if (!loaded_) return false;          // 读失败 → 不清表（旧表还能用）

    map1_.release();                     // ← 清掉旧表
    map2_.release();
    cachedSize_ = cv::Size();

    return true;
}
cv::Mat Calibration::undistort(const cv::Mat &src)
{

    //1,先判断是否成功加载 _load是不是空并且看传入图片是不是空的
    if(!loaded_||src.empty())
    {
        return src;
    }
    //2,判断是否需要重建表,看成员变量map是不是空并且看图片大小是不是一样的

    if(map1_.empty()||src.size()!=cachedSize_)
    {

        cv::initUndistortRectifyMap(K_,dist_,cv::Mat(),K_,src.size(), CV_16SC2,map1_,map2_);
        cachedSize_ = src.size();

    }
    //3,进行查表去畸变并返回
    cv::Mat m;
    cv::remap(src,m,map1_,map2_,cv::INTER_LINEAR);
    return m;
}

