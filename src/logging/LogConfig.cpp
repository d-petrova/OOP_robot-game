#include "LogConfig.h"

#include <fstream>
#include <sstream>
#include <utility>


LogConfig::LogConfig()
    : levels_info_{{LogLevel::kProgramInfo, "program_info"},
        {LogLevel::kGameInfo, "game_info"},
        {LogLevel::kProgramError, "program_error"},
        {LogLevel::kGameError, "game_error"}} {
    for (const LevelInfo& info : levels_info_) {
        is_enabled_by_level_[info.log_level] = true;
    }
}

bool LogConfig::load_from_file(const std::string& file_path,
    std::string& error_message) {
    std::ifstream file(file_path);

    if (!file) {
        error_message = "Cannot open log config file: " + file_path;
        return false;
    }

    std::map<LogLevel, bool> new_values;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream first_word_stream(line);
        std::string first_word;

        if (!(first_word_stream >> first_word) || (first_word[0] == '#')) {
            continue;
        }

        const std::size_t separator_position = line.find('=');

        if (separator_position == std::string::npos) {
            error_message = "Invalid line (expected name=on or name=off): " + line;
            return false;
        }

        line[separator_position] = ' ';

        std::istringstream line_stream(line);
        std::string name;
        std::string value;
        std::string extra_word;

        line_stream >> name >> value;

        if (value.empty() || (line_stream >> extra_word)) {
            error_message = "Invalid line (expected name=on or name=off): " + line;
            return false;
        }

        const LevelInfo* info = find_info_by_name(name);

        if (info == nullptr) {
            error_message = "Unknown log level: " + name;
            return false;
        }

        if ((value != "on") && (value != "off")) {
            error_message = "Value must be on or off for: " + name;
            return false;
        }

        if (new_values.count(info->log_level) > 0) {
            error_message = "Log level is listed twice: " + name;
            return false;
        }

        new_values[info->log_level] = (value == "on");
    }

    for (const LevelInfo& info : levels_info_) {
        if (new_values.count(info.log_level) == 0) {
            error_message = "No value for log level: " + info.name;
            return false;
        }
    }

    is_enabled_by_level_ = std::move(new_values);
    return true;
}

bool LogConfig::is_enabled(LogLevel log_level) const {
    return is_enabled_by_level_.at(log_level);
}

const LogConfig::LevelInfo* LogConfig::find_info_by_name(
    const std::string& name) const {
    for (const LevelInfo& info : levels_info_) {
        if (info.name == name) {
            return &info;
        }
    }

    return nullptr;
}
