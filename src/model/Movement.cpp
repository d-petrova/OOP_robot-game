#include "Movement.h"


MovementResult Movement::move_robot(Robot& robot, int direction_x, int direction_y,
    Game_field& game_field, std::vector<Robot>& robots) {
    Position current_position = robot.get_position();

    int current_x = current_position.get_coord_x();
    int current_y = current_position.get_coord_y();

    int remaining_distance = robot.get_speed()
        - game_field.get_square(current_y, current_x).get_movement_cost();

    bool has_moved = false;
    MovementResult result = MovementResult::kCompleted;

    while (remaining_distance > 0) {
        int next_x = current_x + direction_x;
        int next_y = current_y + direction_y;

        if ((next_x < 0) || (next_x >= game_field.get_width())
            || (next_y < 0) || (next_y >= game_field.get_height())) {
            result = MovementResult::kStoppedByBorder;
            break;
        }

        const Square& next_square = game_field.get_square(next_y, next_x);

        if (!next_square.get_walkable()) {
            result = MovementResult::kStoppedByWall;
            break;
        }

        int movement_cost = next_square.get_movement_cost();

        if (movement_cost > remaining_distance) {
            result = MovementResult::kNotEnoughSpeed;
            break;
        }

        bool robot_found = false;

        for (std::size_t i = 0; i < robots.size(); ++i) {
            Robot& another_robot = robots[i];

            if (&another_robot == &robot) {
                continue;
            }

            if (another_robot.get_position().get_coord_x() == next_x
                && another_robot.get_position().get_coord_y() == next_y
                && another_robot.get_cur_health() > 0) {

                if (!(robot.get_enemy() && another_robot.get_enemy())) {
                    robot.act_with_robots(another_robot);
                }

                robot_found = true;
                break;
            }
        }

        if (robot_found) {
            result = MovementResult::kStoppedByRobot;
            break;
        }

        remaining_distance -= movement_cost;

        current_x = next_x;
        current_y = next_y;

        robot.set_position(Position(current_x, current_y));
        has_moved = true;
    }

    if (has_moved) {
        std::shared_ptr<Status> status =
            game_field.get_square(current_y, current_x)
                .take_random_status_to_square();

        robot.add_status(std::move(status));
    }

    return result;
}