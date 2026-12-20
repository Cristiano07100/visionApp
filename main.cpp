#include <iostream>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include "core/Calibration.h"
#include "core/DefectDetector.h"

// 在图上画出所有缺陷框
static void drawDefects(cv::Mat& vis, const DetectResult& r)
{
    for (size_t i = 0; i < r.defects.size(); i++) {
        const Defect& d = r.defects[i];            // 取第 i 条，用引用不拷贝
        if (d.reason == "no target") continue;
        cv::Point2f pts[4];
        d.box.points(pts);
        for (int j = 0; j < 4; j++)
            cv::line(vis, pts[j], pts[(j + 1) % 4], cv::Scalar(0, 0, 255), 4);
    }
}

int main()
{
    // 1) Calibration：去畸变
    Calibration cal;
    if (!cal.load("D:/projectCode/xiangJiBiaoDing/calib.yml")) {
        std::cout << "load calib failed\n"; return -1;
    }
    cv::Mat left = cv::imread("D:/projectCode/xiangJiBiaoDing/Rescources/left01.jpg");
    cv::Mat fixed = cal.undistort(left);
    std::cout << "undist: " << left.cols << "x" << left.rows
              << " -> " << fixed.cols << "x" << fixed.rows << "\n";

    // 2) 检测 OK 件
    DefectDetector det(85.6 / 860.905);
    cv::Mat img = cv::imread(R"(D:\projectCode\pixelScale\res\card1.jpg)");
    if (img.empty()) { std::cout << "imread failed\n"; return -1; }

    DetectResult r1 = det.detect(img);
    std::cout << "card1:   ok=" << r1.ok << " defects=" << r1.defects.size() << "\n";
    cv::Mat vis1 = img.clone();
    drawDefects(vis1, r1);
    cv::imwrite("D:/projectCode/mainProject/visionApp/demo_ok.jpg", vis1);

    // 3) 检测 NG 件（缩 90%）
    cv::Mat small;
    cv::resize(img, small, cv::Size(), 0.9, 0.9);
    DetectResult r2 = det.detect(small);
    std::cout << "card_ng: ok=" << r2.ok << " defects=" << r2.defects.size() << "\n";
    if (!r2.defects.empty())
        std::cout << "  reason=" << r2.defects[0].reason << "\n";
    cv::Mat vis2 = small.clone();
    drawDefects(vis2, r2);
    cv::imwrite("D:/projectCode/mainProject/visionApp/demo_ng.jpg", vis2);

    // 4) 弹窗
    cv::namedWindow("OK", cv::WINDOW_NORMAL);
    cv::imshow("OK", vis1);
    cv::namedWindow("NG", cv::WINDOW_NORMAL);
    cv::imshow("NG", vis2);
    cv::waitKey(0);          // 按任意键退出
    return 0;
}
