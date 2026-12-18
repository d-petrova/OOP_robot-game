#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "Game_field.h"
#include "Robot.h"
#include "MovementResult.h"
#include <vector>

class Movement {
public:
    MovementResult move_robot(Robot& robot, int direction_x, int direction_y,
                Game_field& game_field, std::vector<Robot>& robots);
};

#endif