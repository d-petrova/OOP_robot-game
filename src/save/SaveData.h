#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include "Level.h"

#include <string>


class SaveData {
public:
    SaveData(std::string mode_name, int level_number, Level level);

    const std::string& get_mode_name() const;
    int get_level_number() const;
    const Level& get_level() const;

private:
    std::string mode_name_;
    int level_number_;
    Level level_;
};

#endif