// Deals with sending data to winsock

#include "buffered_sender.h"
#include "winsockClient.h"

BufferedSender::BufferedSender(size_t maxBufferBytes, ULONGLONG flushTimeoutMs)
    : maxBufferBytes_(maxBufferBytes),
    flushTimeoutMs_(flushTimeoutMs),
    lastFlushTick_(GetTickCount64()) {
}

BufferedSender::~BufferedSender() {
    StopAutoFlush();
    FlushRemaining();
}

void BufferedSender::AddDataToSend(const std::string& data) {
    if (data.empty()) {
        return;
    }

    std::string readyBatch;
    {
        std::lock_guard<std::mutex> lock(bufferMutex_);
        buffer_.append(data);
        if (buffer_.size() >= maxBufferBytes_) {
            readyBatch = TakeBufferLocked();
        }
    }

    if (!readyBatch.empty()) {
        ShipBatch(readyBatch);
    }
}

void BufferedSender::AddDataToSend(char c) {
    AddDataToSend(std::string(1, c));
}

void BufferedSender::FlushIfTimeout() {
    std::string readyBatch;
    {
        std::lock_guard<std::mutex> lock(bufferMutex_);
        if (!buffer_.empty()) {
            ULONGLONG now = GetTickCount64();
            if (now - lastFlushTick_ >= flushTimeoutMs_) {
                readyBatch = TakeBufferLocked();
            }
        }
    }

    if (!readyBatch.empty()) {
        ShipBatch(readyBatch);
    }
}

void BufferedSender::FlushRemaining() {
    std::string readyBatch;
    {
        std::lock_guard<std::mutex> lock(bufferMutex_);
        if (!buffer_.empty()) {
            readyBatch = TakeBufferLocked();
        }
    }

    if (!readyBatch.empty()) {
        ShipBatch(readyBatch);
    }
}

void BufferedSender::StartAutoFlush(ULONGLONG pollIntervalMs) {
    if (running_.exchange(true)) {
        return; // Already running
    }

    timerThread_ = std::thread([this, pollIntervalMs]() {
        while (running_.load()) {
            FlushIfTimeout();
            Sleep(static_cast<DWORD>(pollIntervalMs));
        }
        });
}

void BufferedSender::StopAutoFlush() {
    if (!running_.exchange(false)) {
        return;
    }

    if (timerThread_.joinable()) {
        timerThread_.join();
    }
}

std::string BufferedSender::TakeBufferLocked() {
    std::string out;
    out.swap(buffer_);
    lastFlushTick_ = GetTickCount64();
    return out;
}

void BufferedSender::ShipBatch(const std::string& batch) {
    std::lock_guard<std::mutex> lock(sendMutex_);
    if (!SendWinsockData(batch)) { // Send data
        // Section if wanting to report errors
    }
}