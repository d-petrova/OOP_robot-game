#ifndef SEPARATE_LOG_FILES_H
#define SEPARATE_LOG_FILES_H

#include "LogLevel.h"

#include <string>


class SeparateLogFiles {
public:
    std::string get_file_path(LogLevel log_level) const {
        if ((log_level == LogLevel::kProgramError)
            || (log_level == LogLevel::kGameError)) {
            return "errors.log";
        }

        return "info.log";
    }
};

#endif
