#include "SaveData.h"

#include <utility>

SaveData::SaveData(std::string mode_name, int level_number, Level level)
    : mode_name_(std::move(mode_name)),
      level_number_(level_number),
      level_(std::move(level)) {
}

const std::string& SaveData::get_mode_name() const {
    return mode_name_;
}

int SaveData::get_level_number() const {
    return level_number_;
}

const Level& SaveData::get_level() const {
    return level_;
}