#include "core/DefectDetector.h"

DefectDetector::DefectDetector(double mmPerPx):mmPerPx_(mmPerPx)
{

}

DetectResult DefectDetector::detect(const cv::Mat &frame)const
{
    DetectResult r;
    cv::Mat grey;
    cv::cvtColor(frame,grey,cv::COLOR_BGR2GRAY);

    cv::Mat there;
    cv::threshold(grey,there,0,255,cv::THRESH_BINARY | cv::THRESH_OTSU);

    //找轮廓准备
    std::vector<std::vector<cv::Point>> cons;
    cv::findContours(there,cons,cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    if(cons.empty())
    {
        Defect d;
        d.reason="no target";
        r.defects.emplace_back(d);
        r.ok=false;
        return r;
    }
    //找轮廓的最大轮廓就是我们的目标
    int maxIdx = 0;
    for(int i=0;i<cons.size();i++)
    {
        if(cv::contourArea(cons[i])>cv::contourArea(cons[maxIdx]))
        {
            maxIdx=i;
        }
    }
    //
    cv::RotatedRect rr = cv::minAreaRect(cons[maxIdx]);
    double shortPx = std::min(rr.size.width, rr.size.height);
    double longPx  = std::max(rr.size.width, rr.size.height);
    double s =shortPx*this->mmPerPx_;
    double l =longPx*this->mmPerPx_;
    //自定义标准
    const double stdShort = 54.0;        // 标准短边
    const double tol      = 2.0;         // 允许 ±2mm
    if(std::abs(s-stdShort)>tol)
    {
        Defect d;
        d.area_px=cv::contourArea(cons[maxIdx]);
        d.width_mm=s;
        d.height_mm=l;
        d.box=rr;
        d.reason="size out of range";
        r.defects.emplace_back(d);
        r.ok=false;
    }

    return r;
}
