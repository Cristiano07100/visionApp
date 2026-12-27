#pragma once

#include "Frame.h"
#include <deque>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <utility>
#include <cstddef>


enum class TakeStatus{Ok,Timeout,Stopped};

class FrameQueue
{
public:
    explicit FrameQueue(size_t maxSize=5)
    {
        this->maxSize_=maxSize;
    }

    //生产者,放入一帧
    void put(Frame f)
    {
        std::lock_guard<std::mutex> lock(mu_);
        if(stop_)
        {
            return;
        }
        //满了丢掉一帧
        if(q_.size()>=maxSize_)
        {
            q_.pop_front();
            dropped_++;
        }
        q_.push_back(std::move(f));
        cv_.notify_one();
    }
    //消费者,最多等待timeoutMs秒
    TakeStatus take(Frame& out, int timeoutMs)
    {
        std::unique_lock<std::mutex> lock(mu_);
        bool woke=cv_.wait_for(lock,std::chrono::milliseconds(timeoutMs),[this](){
            return !q_.empty()||stop_;
        });

        if(!woke)
        {
            return TakeStatus::Timeout;
        }
        if(q_.empty())
        {
            return  TakeStatus::Stopped;
        }
        out=q_.front();
        q_.pop_front();
        return TakeStatus::Ok;
    }

    size_t dropped()
    {
        std::lock_guard<std::mutex> lock(mu_);
        return dropped_;
    }
    void stop()
    {
        std::lock_guard<std::mutex> lock(mu_);
        stop_ = true;
        cv_.notify_all();
    }



private:
    std::mutex mu_;
    std::condition_variable cv_;
    std::deque<Frame> q_;//存放帧的容器
    size_t maxSize_;  //容量上限
    size_t dropped_ =0;//丢帧数量
    bool stop_ = false;//停止标志
};