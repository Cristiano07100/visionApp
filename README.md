# 工业视觉检测软件（开发中）

C++17 / Qt6 / OpenCV 4.11 · 设备上位机 · 视觉检测

## 当前功能

- **采集层**：`IFrameSource` 纯虚接口 + `FileSource`（目录遍历 / 循环播放）
- **帧队列**：`FrameQueue` —— 有界 `std::deque` + 条件变量 + `wait_for` 超时，`take` 返回 `Ok / Timeout / Stopped` 三态；满时丢最旧并计数；帧带 `id` 与采集时间戳 `tsUs`
- **检测**：灰度 → OTSU 阈值 → 形态学 → `findContours` → `minAreaRect` → 尺寸判定 OK/NG（结果单位 mm）
- **标定**：棋盘格 13 张 9×6，`calibrateCamera` 求内参/畸变（**RMS = 0.41 px**）；`Calibration` 懒初始化 map + `remap` 去畸变

## 目录

```
main.cpp
src/core/   IFrameSource.h  FileSource.h/.cpp  Frame.h
            FrameQueue.h  DetectResult.h  DefectDetector.h/.cpp  Calibration.h/.cpp
```

## 关键数据

- 像素当量 **0.09945 mm/px**（85.6 mm 银行卡长边 / 860.9 px）
- 重复测量 20 次：均值 53.95 mm（标称 54），**σ = 0.72 mm**

## 状态

12/20 v0.1：控制台 demo 跑通（读图 → 检测 → 画框 → 打印 OK/NG）。
后续：多线程采集/算法线程、UI、Modbus 通信、结果落库。
