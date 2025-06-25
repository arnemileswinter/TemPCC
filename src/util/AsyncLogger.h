#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <fstream>
#include <sstream>
#include <memory>

class AsyncLogger {
public:
    static AsyncLogger& getInstance();
    static AsyncLogger& getValidationInstance();
    void log(const std::string& message);
    void setLogFile(const std::string& filePath);

private:
    AsyncLogger();
    ~AsyncLogger();
    AsyncLogger(const AsyncLogger&) = delete;
    AsyncLogger& operator=(const AsyncLogger&) = delete;

    void worker();

    std::queue<std::string> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_condition;
    std::thread m_workerThread;
    std::ofstream m_logFile;
    bool m_exit = false;
}; 