#include <iostream>
#include <QCoreApplication>
#include <QThread>
#include <opencv2/imgcodecs.hpp>
#include "core/FileSource.h"
#include "core/FrameQueue.h"
#include "core/DefectDetector.h"
#include "app/DetectResultMeta.h"
#include "app/DetectionWorker.h"

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    qRegisterMetaType<DetectResult>("DetectResult");

    FileSource src("D:/projectCode/pixelScale/res", true);
    if (!src.open()) { std::cout << "open failed\n"; return -1; }

    FrameQueue q(8);
    DefectDetector det(85.6 / 860.905);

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
                         if (++got == 8) { worker->requestStop(); q.stop(); }
                     });

    // worker 干完 → 线程退出；线程退完 → 事件循环退出
    QObject::connect(worker, &DetectionWorker::finished, &app, [&]() { thread.quit(); });
    QObject::connect(&thread, &QThread::finished, worker, &QObject::deleteLater);
    QObject::connect(&thread, &QThread::finished, &app, &QCoreApplication::quit);

    // 主线程先塞 8 帧（当采集线程用）
    cv::Mat m; uint64_t id = 0;
    for (int i = 0; i < 8; ++i) {
        if (!src.grab(m)) break;
        Frame f; f.image = m; f.id = id++; f.tsUs = 0;
        q.put(std::move(f));
    }

    thread.start();
    int rc = app.exec();
    thread.wait();
    std::cout << "done dropped=" << q.dropped() << "\n";
    return rc;
}
