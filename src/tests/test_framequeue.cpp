#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <cstdlib>
#include "core/FrameQueue.h"

static void check(bool cond, const char* what)
{
    std::cout << (cond ? "[PASS] " : "[FAIL] ") << what << "\n";
    if (!cond) std::exit(1);
}

// 1. 满丢最旧
static void test_dropOldest()
{
    FrameQueue q(5);
    for (int i = 0; i < 6; ++i) {
        Frame f;
        f.id = static_cast<uint64_t>(i);
        q.put(std::move(f));
    }
    Frame out;
    for (uint64_t expect = 1; expect <= 5; ++expect) {
        TakeStatus st = q.take(out, 100);
        check(st == TakeStatus::Ok && out.id == expect, "满丢最旧: 依次取到 1..5");
    }
    check(q.dropped() == 1, "满丢最旧: dropped()==1");
}

// 2. 空队列超时
static void test_timeout()
{
    FrameQueue q(5);
    Frame out;
    auto t0 = std::chrono::steady_clock::now();
    TakeStatus st = q.take(out, 100);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::steady_clock::now() - t0).count();

    check(st == TakeStatus::Timeout, "空队列 take(100ms) -> Timeout");
    check(ms >= 90, "超时耗时约 100ms");
}
// 3. stop 唤醒阻塞的 take
static void test_stopWakes()
{
    FrameQueue q(5);
    std::atomic<bool> gotStopped{false};

    std::thread consumer([&]() {
        Frame out;
        TakeStatus st = q.take(out, 5000);   // 睡 5 秒，等 stop 叫醒
        gotStopped = (st == TakeStatus::Stopped);
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));  // 等它真的睡下
    q.stop();
    consumer.join();

    check(gotStopped.load(), "stop() 唤醒阻塞的 take -> Stopped");
}

// 4. 并发压测：1 生产 10000 帧 + 1 消费
static void test_concurrent()
{
    const int N = 10000;
    FrameQueue q(5);
    std::atomic<int> taken{0};

    std::thread consumer([&]() {
        Frame out;
        while (true) {
            TakeStatus st = q.take(out, 100);
            if (st == TakeStatus::Ok) { ++taken; continue; }
            if (st == TakeStatus::Stopped) break;
            // Timeout：生产没停，继续等
        }
    });

    for (int i = 0; i < N; ++i) {
        Frame f;
        f.id = static_cast<uint64_t>(i);
        q.put(std::move(f));
    }
    q.stop();
    consumer.join();

    check(static_cast<size_t>(taken.load()) + q.dropped() == static_cast<size_t>(N),
          "并发: 取到 + dropped == N");
}

int main()
{
    test_dropOldest();
    test_timeout();
    test_stopWakes();
    test_concurrent();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
