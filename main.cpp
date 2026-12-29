#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <QCoreApplication>
#include <QThread>
#include <opencv2/imgcodecs.hpp>
#include "core/FileSource.h"
#include "core/FrameQueue.h"
#include "core/DefectDetector.h"
#include "app/DetectResultMeta.h"
#include "app/DetectionWorker.h"
#include "core/Config.h"
#include "core/MockSource.h"
static int64_t nowUs()
{
    using namespace std::chrono;
    return duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    qRegisterMetaType<DetectResult>("DetectResult");

    Config cfg;
    if (!cfg.load("D:/projectCode/mainProject/visionApp/config.ini")) {
        std::cout << "load config failed\n";
        return -1;
    }
    std::cout << "cfg mmPerPx=" << cfg.mmPerPx() << " std=" << cfg.stdShortMm()
              << " tol=" << cfg.tolMm() << " cap=" << cfg.queueCapacity()
              << " loop=" << cfg.sourceLoop() << "\n";


    MockSource mock(30.0, 700, 1000);
    if (!mock.open()) { std::cout << "mock open failed\n"; return -1; }

    FrameQueue q(cfg.queueCapacity());
    DefectDetector det(cfg.mmPerPx(), cfg.stdShortMm(), cfg.tolMm());

    DetectionWorker* worker = new DetectionWorker(&q, &det);   // 注意：无 parent
    QThread thread;
    worker->moveToThread(&thread);

    // 线程起来后 → 跑 worker 的消费循环
    QObject::connect(&thread, &QThread::started, worker, &DetectionWorker::run);

    // 每出一帧结果 → 主线程打印；第 8 帧后按顺序叫停
    int got = 0;
    QObject::connect(worker, &DetectionWorker::resultReady, &app,
                     [&](const DetectResult& r) {
                         std::cout << "result frame=" << r.frameId << " ok=" << r.ok
                                   << " defects=" << r.defects.size() << "\n";
                          ++got;
                     });

    // worker 干完 → 线程退出；线程退完 → 事件循环退出
    QObject::connect(worker, &DetectionWorker::finished, &app, [&]() { thread.quit(); });
    QObject::connect(&thread, &QThread::finished, worker, &QObject::deleteLater);
    QObject::connect(&thread, &QThread::finished, &app, &QCoreApplication::quit);

    thread.start();    // 先让算法线程起来，免得队列先被塞满
    // 当采集线程
    std::atomic<bool> collecting{true};
    std::thread collector([&](){
        cv::Mat m;
        int id=0;
        for(int i=0;i<20&&collecting.load();i++)
        {
            if(!mock.grab(m))
            {
                break;
            }
            Frame f;
            f.id=i;
            f.image=m;
            f.tsUs=nowUs();
            q.put(std::move(f));
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
         q.stop();
    });



    int rc = app.exec();
    collecting = false;
    collector.join();
    thread.wait();
    std::cout << "done got=" << got << " dropped=" << q.dropped() << "\n";
    return rc;
}
