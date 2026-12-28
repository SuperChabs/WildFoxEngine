#include "FileLogger.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <filesystem>

#include "../platform/PlatformTime.h"
#include "core/FilePath.h"

namespace fs = std::filesystem;

FileLogger::FileLogger() {
    const auto &fullPath = FilePath::RelativeToAbsolute("log");

    m_folderName = fullPath;

    // create_directories: the parent (e.g. a game's data/) may not exist yet either;
    // error_code instead of throwing, a missing log folder must not stop the app
    std::error_code ec;
    fs::create_directories(m_folderName, ec);
}

FileLogger::~FileLogger() {
    m_isShuttingDown.store(true);

    std::lock_guard lock(m_fileMutex);
    if (m_file.is_open()) {
        m_file.flush();
        m_file.close();
    }
}

void FileLogger::write(const LogData &data) {
    if (m_isShuttingDown.load()) return;

    std::lock_guard lock(m_fileMutex);

    if (!m_file.is_open())
        OpenLogFile(data);

    const char *lvl = LevelToString(data.lvl);
    const char *cat = CategoryToString(data.cat);

    if (m_file.is_open()) {
        if (data.showOrigin)
            m_file << std::format("[{}] [{}] [{}] {} ({}:{})",
                                m_timeStr,
                                lvl,
                                cat,
                                data.m,
                                data.f,
                                data.line) << std::endl;
        else
            m_file << std::format("[{}] [{}] [{}] {}",
                                m_timeStr,
                                lvl,
                                cat,
                                data.m) << std::endl;

        m_file.flush();
    }
}

void FileLogger::OpenLogFile(const LogData &data) {
    m_timeStr = FormatTime(data.timestamp);
    std::string dateStr = FormatDate(data.timestamp);

    m_logPath = m_folderName + "/" + std::format("log-{}-{}.txt", dateStr, m_timeStr);
    m_file.open(m_logPath, std::ios::app);
}

const char *FileLogger::LevelToString(const LogLevel lvl) {
    switch (lvl) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INPUT: return "INPUT";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}


const char *FileLogger::CategoryToString(const LogCategory cat) {
    switch (cat) {
        case LogCategory::CORE: return "CORE";
        case LogCategory::RENDERING: return "RENDERING";
        case LogCategory::UI: return "UI";
        case LogCategory::OTHER: return "OTHER";
        default: return "UNKNOWN";
    }
}

std::string FileLogger::FormatTime(const std::chrono::system_clock::time_point &tp) {
    const auto time = std::chrono::system_clock::to_time_t(tp);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  tp.time_since_epoch()
              ) % 1000;

    std::tm tm_snapshot;

    PortableLocalTime(time, tm_snapshot);

    std::ostringstream oss;
    oss << std::put_time(&tm_snapshot, "%H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();

    return oss.str();
}

std::string FileLogger::FormatDate(const std::chrono::system_clock::time_point &tp) {
    const auto time = std::chrono::system_clock::to_time_t(tp);
    std::tm tm_snapshot;

    PortableLocalTime(time, tm_snapshot);

    std::ostringstream oss;
    oss << std::put_time(&tm_snapshot, "%Y-%m-%d");
    return oss.str();
}