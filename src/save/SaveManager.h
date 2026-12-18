#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include "FieldSerializer.h"
#include "Level.h"
#include "RobotSerializer.h"
#include "SaveData.h"
#include "SaveReader.h"

#include <ostream>
#include <string>


class SaveManager {
public:
    void save(const std::string& mode_name, int level_number,
        const Level& level, const std::string& file_path) const;

    SaveData load(const std::string& file_path) const;

private:
    void write_level(const Level& level, std::ostream& output) const;
    Level read_level(SaveReader& reader) const;

    static constexpr const char* kFormatMarker = "SAVE_V1";
    static constexpr int kMaxRobotsCount = 50;

    FieldSerializer field_serializer_;
    RobotSerializer robot_serializer_;
};

#endif