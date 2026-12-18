#ifndef SINGLE_LOG_FILE_H
#define SINGLE_LOG_FILE_H

#include "LogLevel.h"

#include <string>


class SingleLogFile {
public:
    std::string get_file_path(LogLevel /*log_level*/) const {
        return "game.log";
    }
};

#endif
