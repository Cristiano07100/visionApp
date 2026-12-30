#include <QApplication>
#include <QThread>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <thread>
#include <iostream>

#include "core/Config.h"
#include "core/MockSource.h"
#include "core/FrameQueue.h"
#include "core/DefectDetector.h"
#include "app/DetectionWorker.h"
#include "app/DetectResultMeta.h"
#include "app/MainWindow.h"

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    qRegisterMetaType<DetectResult>("DetectResult");

    Config cfg;
    if (!cfg.load("D:/projectCode/mainProject/visionApp/config.ini"))
        std::cout << "config.ini not found, using defaults\n";

    MainWindow w;
    w.show();

    MockSource mock(30.0, 700, 1000);
    if (!mock.open()) { std::cout << "mock open failed\n"; return -1; }

    FrameQueue q(cfg.queueCapacity());
    DefectDetector det(cfg.mmPerPx(), cfg.stdShortMm(), cfg.tolMm());

    DetectionWorker* worker = new DetectionWorker(&q, &det);
    QThread thread;
    worker->moveToThread(&thread);

    QObject::connect(&thread, &QThread::started, worker, &DetectionWorker::run);
    QObject::connect(worker, &DetectionWorker::resultReady, &w, &MainWindow::onResult);
    QObject::connect(worker, &DetectionWorker::finished, &app, [&]() { thread.quit(); });
    QObject::connect(&thread, &QThread::finished, worker, &QObject::deleteLater);
    QObject::connect(&thread, &QThread::finished, &app, &QCoreApplication::quit);

    thread.start();

    std::thread collector([&]() {
        cv::Mat m;
        for (int i = 0; i < 100; ++i) {
            if (!mock.grab(m)) break;
            Frame f;
            f.id = static_cast<uint64_t>(i);
            f.image = m;
            f.tsUs = 0;
            q.put(std::move(f));
        }
        q.stop();
    });

    int rc = app.exec();

    collector.join();
    thread.wait();
    return rc;
}