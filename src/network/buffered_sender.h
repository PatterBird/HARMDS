#pragma once

#include <windows.h>
#include <string>
#include <mutex>
#include <thread>
#include <atomic>

class BufferedSender {
public:
    BufferedSender(size_t maxBufferBytes, ULONGLONG flushTimeoutMs);
    ~BufferedSender();

    BufferedSender(const BufferedSender&) = delete;
    BufferedSender& operator=(const BufferedSender&) = delete;

    void AddDataToSend(const std::string& data);
    void AddDataToSend(char c);
    void FlushIfTimeout();
    void FlushRemaining();

    // AutoFlush will send data on a timer so the buffer does not need to be completely full
    void StartAutoFlush(ULONGLONG pollIntervalMs = 100);
    void StopAutoFlush();

private:
    std::string TakeBufferLocked();
    void ShipBatch(const std::string& batch);

    size_t maxBufferBytes_;
    ULONGLONG flushTimeoutMs_;
    ULONGLONG lastFlushTick_;

    std::string buffer_;
    std::mutex bufferMutex_;
    std::mutex sendMutex_;

    std::atomic<bool> running_{ false };
    std::thread timerThread_;
};