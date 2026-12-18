#ifndef LOGGER_H
#define LOGGER_H

#include "LogLevel.h"

#include <string>


class Logger {
public:
    virtual ~Logger() = default;

    virtual void log(LogLevel log_level, const std::string& message) = 0;
};

#endif
