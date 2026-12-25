#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include <atomic>
#include <chrono>

#include "Logger.h"

class FileLogger : public ILogSink {
    std::string   m_folderName;
    std::string   m_timeStr;
    std::string   m_logPath;
    std::ofstream m_file;

    std::atomic<bool> m_isShuttingDown{false};
    std::mutex        m_fileMutex;

public:
    FileLogger();

    ~FileLogger() override;

    void write(const LogData &data) override;

private:
    void OpenLogFile(const LogData &data);

    static const char *LevelToString(LogLevel lvl);

    static const char *CategoryToString(LogCategory cat);

    static std::string FormatTime(const std::chrono::system_clock::time_point &tp);

    static std::string FormatDate(const std::chrono::system_clock::time_point &tp);
};