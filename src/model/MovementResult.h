#ifndef MOVEMENT_RESULT_H
#define MOVEMENT_RESULT_H


enum class MovementResult {
    kCompleted,
    kStoppedByBorder,
    kStoppedByWall,
    kNotEnoughSpeed,
    kStoppedByRobot
};

#endif
