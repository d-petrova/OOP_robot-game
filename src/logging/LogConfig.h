#ifndef LOG_CONFIG_H
#define LOG_CONFIG_H

#include "LogLevel.h"

#include <map>
#include <string>
#include <vector>


class LogConfig {
public:
    LogConfig();

    bool load_from_file(const std::string& file_path,
        std::string& error_message);

    bool is_enabled(LogLevel log_level) const;

private:
    struct LevelInfo {
        LogLevel log_level;
        std::string name;
    };

    const LevelInfo* find_info_by_name(const std::string& name) const;

    std::vector<LevelInfo> levels_info_;
    std::map<LogLevel, bool> is_enabled_by_level_;
};

#endif
