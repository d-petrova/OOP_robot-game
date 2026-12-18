#ifndef GAME_LAUNCHER_H
#define GAME_LAUNCHER_H

#include "KeyBindings.h"
#include "Logger.h"

#include <memory>
#include <string>


class GameLauncher {
public:
    int launch(const std::string& mode_name) const;

private:
    template <typename LevelGenerator>
    void run_game(LevelGenerator level_generator,
        const KeyBindings& key_bindings, const std::shared_ptr<Logger>& logger,
        const std::string& notice) const;

    std::string join_notices(const std::string& first_notice,
        const std::string& second_notice) const;

    static constexpr const char* kControlsFilePath = "config/controls.txt";
    static constexpr const char* kLevelsFilePath = "config/levels.txt";
    static constexpr const char* kLogConfigFilePath = "config/log_config.txt";
    static constexpr int kRandomLevelsCount = 3;
};

#endif