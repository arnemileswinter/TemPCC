#include "AsyncLogger.h"
#include <iostream>

AsyncLogger& AsyncLogger::getInstance() {
    static AsyncLogger instance;
    return instance;
}

AsyncLogger& AsyncLogger::getValidationInstance() {
    static AsyncLogger validationInstance;
    return validationInstance;
}

AsyncLogger::AsyncLogger() {
    m_workerThread = std::thread(&AsyncLogger::worker, this);
}

AsyncLogger::~AsyncLogger() {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_exit = true;
    }
    m_condition.notify_all();
    if (m_workerThread.joinable()) {
        m_workerThread.join();
    }
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

void AsyncLogger::setLogFile(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
    m_logFile.open(filePath, std::ios::out | std::ios::app);
    if (!m_logFile.is_open()) {
        std::cerr << "Error: Cannot open log file " << filePath << std::endl;
    } else {
        std::cout << "AsyncLogger: Successfully opened log file: " << filePath << std::endl;
    }
}

void AsyncLogger::log(const std::string& message) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(message);
        std::cout << "AsyncLogger: Queued message (queue size: " << m_queue.size() << "): " << message.substr(0, 50) << "..." << std::endl;
    }
    m_condition.notify_one();
}

void AsyncLogger::worker() {
    std::cout << "AsyncLogger: Worker thread started" << std::endl;
    while (true) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_condition.wait(lock, [this] { return !m_queue.empty() || m_exit; });

        while (!m_queue.empty()) {
            std::string message = m_queue.front();
            m_queue.pop();
            
            if (m_logFile.is_open()) {
                lock.unlock();
                m_logFile << message << std::endl;
                m_logFile.flush();
                std::cout << "AsyncLogger: Wrote message to file: " << message.substr(0, 50) << "..." << std::endl;
                lock.lock();
            } else {
                std::cerr << "AsyncLogger: Log file not open, message lost: " << message.substr(0, 50) << "..." << std::endl;
            }
        }

        if (m_exit) {
            std::cout << "AsyncLogger: Worker thread exiting" << std::endl;
            break;
        }
    }
} 