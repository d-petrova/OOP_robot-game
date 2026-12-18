#ifndef FILE_LOGGER_H
#define FILE_LOGGER_H

#include "LogConfig.h"
#include "LogLevel.h"
#include "Logger.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <utility>


template <typename FilePolicy>
class FileLogger : public Logger {
public:
    explicit FileLogger(LogConfig log_config, FilePolicy file_policy = FilePolicy())
        : log_config_(std::move(log_config)),
          file_policy_(std::move(file_policy)) {
    }

    void log(LogLevel log_level, const std::string& message) override {
        if (!log_config_.is_enabled(log_level)) {
            return;
        }

        
        std::ofstream& file = get_file(file_policy_.get_file_path(log_level));

        if (!file) {
            return;
        }

        file << get_current_time_text() << " [" << get_level_name(log_level)
             << "] " << message << '\n';
        file.flush();
    }

private:
    std::ofstream& get_file(const std::string& file_path) {
        auto found = files_.find(file_path);

        if (found == files_.end()) {
            found = files_.emplace(file_path, std::ofstream(file_path, std::ios::app)).first;
        }

        return found->second;
    }

    std::string get_current_time_text() const {
        const std::time_t now = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());

        std::ostringstream stream;
        stream << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S");

        return stream.str();
    }

    std::string get_level_name(LogLevel log_level) const {
        switch (log_level) {
            case LogLevel::kProgramInfo:
                return "PROGRAM INFO";
            case LogLevel::kGameInfo:
                return "GAME INFO";
            case LogLevel::kProgramError:
                return "PROGRAM ERROR";
            case LogLevel::kGameError:
                return "GAME ERROR";
        }

        return "UNKNOWN";
    }

    LogConfig log_config_;
    FilePolicy file_policy_;
    std::map<std::string, std::ofstream> files_;
};

#endif
