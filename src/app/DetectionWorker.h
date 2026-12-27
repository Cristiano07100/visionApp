#ifndef DETECTIONWORKER_H
#define DETECTIONWORKER_H

#pragma once
#include <QObject>
#include <atomic>
#include "core/FrameQueue.h"
#include "core/DefectDetector.h"
#include "core/DetectResult.h"

class DetectionWorker : public QObject
{
    Q_OBJECT
public:
    explicit DetectionWorker(FrameQueue* q, DefectDetector* det, QObject* parent = nullptr);
     void requestStop();
     void run();
signals:
     void resultReady(DetectResult r);
     void finished();

private:
    FrameQueue *q_;
    DefectDetector *det_;
    std::atomic<bool> running_{true};
};

#endif // DETECTIONWORKER_H
