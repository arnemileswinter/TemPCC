#include "AsyncLogger.h"
#include <iostream>

AsyncLogger& AsyncLogger::getInstance() {
    static AsyncLogger instance;
    return instance;
}

AsyncLogger::AsyncLogger() {
    m_workerThread = std::thread(&AsyncLogger::worker, this);
}

AsyncLogger::~AsyncLogger() {
    if (m_workerThread.joinable()) {
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_exit = true;
        }
        m_condition.notify_one();
        m_workerThread.join();
    }
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

void AsyncLogger::setLogFile(const std::string& filePath) {
    std::unique_lock<std::mutex> lock(m_mutex);
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
    m_logFile.open(filePath, std::ios::out | std::ios::app);
    if (!m_logFile.is_open()) {
        std::cerr << "Failed to open log file: " << filePath << std::endl;
    }
}

void AsyncLogger::log(const std::string& message) {
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_queue.push(message);
    }
    m_condition.notify_one();
}

void AsyncLogger::worker() {
    while (true) {
        std::queue<std::string> local_queue;
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_condition.wait(lock, [this] { return !m_queue.empty() || m_exit; });

            if (m_exit && m_queue.empty()) {
                break;
            }
            m_queue.swap(local_queue);
        }

        while(!local_queue.empty()) {
            std::string message = local_queue.front();
            local_queue.pop();
            
            if (m_logFile.is_open()) {
                m_logFile << message << std::endl;
            } else {
                std::cerr << message << std::endl;
            }
        }
    }
} 