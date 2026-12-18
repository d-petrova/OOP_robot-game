#include "GameLauncher.h"

#include "FileLogger.h"
#include "FixedLevelGenerator.h"
#include "Game.h"
#include "GameController.h"
#include "GameModeNames.h"
#include "InfiniteLevelGenerator.h"
#include "LogConfig.h"
#include "RandomLevelGenerator.h"
#include "SeparateLogFiles.h"
#include "SingleLogFile.h"

#include <iostream>
#include <stdexcept>
#include <utility>


namespace {
    using ProgramLogger = FileLogger<SingleLogFile>;
}

int GameLauncher::launch(const std::string& mode_name) const {
    KeyBindings key_bindings;
    std::string controls_message;

    if (!key_bindings.load_from_file(kControlsFilePath, controls_message)) {
        controls_message = "Controls file is invalid: " + controls_message
            + ". Default controls are used.";
    }

    LogConfig log_config;
    std::string log_message;

    if (!log_config.load_from_file(kLogConfigFilePath, log_message)) {
        log_message = "Log config file is invalid: " + log_message
            + ". All log levels are enabled.";
    }

    const std::shared_ptr<Logger> logger = std::make_shared<ProgramLogger>(
        log_config);
    const std::string notice = join_notices(controls_message, log_message);

    logger->log(LogLevel::kProgramInfo, "Program started in mode " + mode_name);

    try {
        if (mode_name == GameModeNames::kFixed) {
            run_game(FixedLevelGenerator(kLevelsFilePath), key_bindings, logger,
                notice);
        }
        else if (mode_name == GameModeNames::kRandom) {
            run_game(RandomLevelGenerator<kRandomLevelsCount>(), key_bindings,
                logger, notice);
        }
        else if (mode_name == GameModeNames::kInfinite) {
            run_game(InfiniteLevelGenerator(), key_bindings, logger, notice);
        }
        else {
            logger->log(LogLevel::kProgramError, "Unknown game mode: " + mode_name);
            std::cerr << "Unknown game mode: " << mode_name << ". Use "
                << GameModeNames::kFixed << ", " << GameModeNames::kRandom
                << " or " << GameModeNames::kInfinite << ".\n";
            return 1;
        }
    }
    catch (const std::runtime_error& error) {
        logger->log(LogLevel::kProgramError,
            std::string("The program stopped because of an error: ") + error.what());
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    logger->log(LogLevel::kProgramInfo, "Program finished");

    return 0;
}

template <typename LevelGenerator>
void GameLauncher::run_game(LevelGenerator level_generator,
    const KeyBindings& key_bindings, const std::shared_ptr<Logger>& logger,
    const std::string& notice) const {
    GameController<LevelGenerator> controller(std::move(level_generator),
        key_bindings, logger, notice);

    controller.run();
}

std::string GameLauncher::join_notices(const std::string& first_notice,
    const std::string& second_notice) const {
    if (first_notice.empty()) {
        return second_notice;
    }

    if (second_notice.empty()) {
        return first_notice;
    }

    return first_notice + '\n' + second_notice;
}