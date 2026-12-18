#include "RobotSerializer.h"

#include <stdexcept>


void RobotSerializer::write(const Robot& robot, std::ostream& output) const {
    output << "robot " << robot.get_enemy() << ' '
           << robot.get_max_health() << ' ' << robot.get_cur_health() << ' '
           << robot.get_attack_indicator() << ' '
           << robot.get_max_energy() << ' ' << robot.get_cur_energy() << ' '
           << robot.get_cur_experience() << ' '
           << robot.get_rank_up_experience() << ' '
           << robot.get_heal_amount() << ' ' << robot.get_rank() << ' '
           << robot.get_position().get_coord_x() << ' '
           << robot.get_position().get_coord_y() << ' '
           << robot.get_speed() << '\n';
    

    output << "abilities " << robot.get_abilities_count() << '\n';

    for (int i = 0; i < robot.get_abilities_count(); ++i) {
        ability_serializer_.write(*robot.get_ability(i), output);
    }

    output << "statuses " << robot.get_statuses_count() << '\n';

    for (int i = 0; i < robot.get_statuses_count(); ++i) {
        status_serializer_.write(robot.get_status(i), output);
    }
}

Robot RobotSerializer::read(SaveReader& reader) const {
    reader.expect_word("robot");
    
    const bool is_enemy = reader.read_bool("robot enemy flag");
    const int max_health = reader.read_positive_int("robot max health");
    const int cur_health = reader.read_int(0, max_health, "robot health");
    const int attack_indicator = reader.read_positive_int("robot attack");
    const int max_energy = reader.read_positive_int("robot max energy");
    const int cur_energy = reader.read_int(0, max_energy, "robot energy");
    const int cur_experience = reader.read_int(0,
        std::numeric_limits<int>::max(), "robot experience");
    const int rank_up_experience = reader.read_positive_int(
        "robot rank up experience");
    const int heal_amount = reader.read_positive_int("robot heal amount");
    const int rank = reader.read_positive_int("robot rank");
    const int position_x = reader.read_int(0,
        std::numeric_limits<int>::max(), "robot x");
    const int position_y = reader.read_int(0,
        std::numeric_limits<int>::max(), "robot y");
    const int speed = reader.read_positive_int("robot speed");

    try {
        Robot robot(max_health, max_energy, attack_indicator,
            rank_up_experience, is_enemy, heal_amount,
            Position(position_x, position_y), speed);

        robot.set_cur_health(cur_health);
        robot.set_cur_energy(cur_energy);
        robot.set_cur_experience(cur_experience);
        robot.set_rank(rank);

        reader.expect_word("abilities");
        const int abilities_count = reader.read_int(0, kMaxAbilitiesCount,
            "robot abilities count");

        for (int i = 0; i < abilities_count; ++i) {
            robot.add_ability(ability_serializer_.read(reader));
        }

        reader.expect_word("statuses");
        const int statuses_count = reader.read_int(0, kMaxStatusesCount,
            "robot statuses count");

        for (int i = 0; i < statuses_count; ++i) {
            robot.add_status(status_serializer_.read(reader), false);
        }

        return robot;
    }
    catch (const std::logic_error& error) {
        reader.fail(error.what());
    }
}