#pragma once
#include <opencv2/core.hpp>
#include <vector>
#include <iostream>
#include <cstdint>
#include <string>
//单个缺陷
struct Defect
{
    double area_px=0;   //缺陷的面积
    double width_mm=0;  //缺陷的宽的
    double height_mm=0;   //缺陷的高度
    cv::RotatedRect box;//矩形,用于画缺陷
    std::string reason;   //缺陷的原因,例如面积不够,宽度不够
};

//一帧的检测结果
struct DetectResult
{
    bool ok=true;
     uint64_t frameId = 0;   // 来自 Frame.id
    int64_t  tsUs = 0; //采集的时刻
    std::vector<Defect> defects;//空代表没有缺陷,设置容器是因为一帧图不可能只有一处缺陷,也是为了程序的可拓展性
};


