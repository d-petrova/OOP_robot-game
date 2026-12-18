#include "SaveManager.h"

#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <utility>
#include <vector>


void SaveManager::save(const std::string& mode_name, int level_number,
    const Level& level, const std::string& file_path) const {
    if (level.get_state() != GameState::kPlayerTurn) {
        throw std::logic_error("The game can be saved only during the player's turn");
    }

    if (mode_name.empty() || (mode_name.find_first_of(" \t\r\n") != std::string::npos)) {
        throw std::invalid_argument("Invalid game mode name");
    }

    const std::string temporary_path = file_path + ".tmp";

    {
        std::ofstream file(temporary_path);

        if (!file) {
            throw std::runtime_error("Cannot create save file: " + file_path);
        }

        file << kFormatMarker << '\n'
             << "mode " << mode_name << '\n'
             << "level " << level_number << '\n';

        write_level(level, file);
        file.flush();

        if (!file) {
            throw std::runtime_error("Cannot write save file: " + file_path);
        }
    }

    if (std::rename(temporary_path.c_str(), file_path.c_str()) != 0) {
        std::remove(temporary_path.c_str());
        throw std::runtime_error("Cannot replace save file: " + file_path);
    }
}

SaveData SaveManager::load(const std::string& file_path) const {
    std::ifstream file(file_path);

    if (!file) {
        throw std::runtime_error("Cannot open save file: " + file_path);
    }

    SaveReader reader(file);

    reader.expect_word(kFormatMarker);
    reader.expect_word("mode");
    const std::string mode_name = reader.read_word("game mode name");
    reader.expect_word("level");
    const int level_number = reader.read_positive_int("level number");

    return SaveData(mode_name, level_number, read_level(reader));
}

void SaveManager::write_level(const Level& level, std::ostream& output) const {
    field_serializer_.write(level.get_game_field(), output);

    const std::vector<Robot>& robots = level.get_robots();

    output << "robots " << robots.size() << '\n';

    for (const Robot& robot : robots) {
        robot_serializer_.write(robot, output);
    }
}

Level SaveManager::read_level(SaveReader& reader) const {
    Game_field game_field = field_serializer_.read(reader);

    reader.expect_word("robots");
    const int robots_count = reader.read_int(1, kMaxRobotsCount, "robots count");

    std::vector<Robot> robots;

    for (int i = 0; i < robots_count; ++i) {
        robots.push_back(robot_serializer_.read(reader));
    }

    try {
        return Level(std::move(game_field), std::move(robots));
    }
    catch (const std::invalid_argument& error) {
        reader.fail(error.what());
    }
}