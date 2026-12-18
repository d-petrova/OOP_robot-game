#ifndef ROBOT_SERIALIZER_H
#define ROBOT_SERIALIZER_H

#include "AbilitySerializer.h"
#include "Robot.h"
#include "SaveReader.h"
#include "StatusSerializer.h"

#include <limits>
#include <ostream>

class RobotSerializer {
public:
    void write(const Robot& robot, std::ostream& output) const;
    Robot read(SaveReader& reader) const;

private:
    static constexpr int kMaxAbilitiesCount = 10;
    static constexpr int kMaxStatusesCount = 10;

    AbilitySerializer ability_serializer_;
    StatusSerializer status_serializer_;
};

#endif