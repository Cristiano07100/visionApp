#include "DetectionWorker.h"

DetectionWorker::DetectionWorker(FrameQueue *q, DefectDetector *det, QObject *parent)
    : QObject(parent),q_(q), det_(det)
{


}

void DetectionWorker::requestStop()
{
    this->running_=false;
}

void DetectionWorker::run()
{
    while(running_.load())
    {
        Frame f;
        TakeStatus st =q_->take(f,200);
        if(st==TakeStatus::Timeout) continue;
        if(st==TakeStatus::Stopped) break;

        DetectResult r =det_->detect(f.image);
        r.frameId=f.id;
        r.tsUs=f.tsUs;
        emit resultReady(r);
    }
     emit finished();
}
