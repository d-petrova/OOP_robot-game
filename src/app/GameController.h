#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "CommandReader.h"
#include "Game.h"
#include "Game_visual.h"
#include "KeyBindings.h"
#include "Logger.h"
#include "LogLevel.h"
#include "SaveManager.h"

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>


template <typename LevelGenerator>
class GameController {
public:
    GameController(LevelGenerator level_generator,
        const KeyBindings& key_bindings, std::shared_ptr<Logger> logger,
        std::string notice)
        : level_generator_(std::move(level_generator)),
          command_reader_(key_bindings), game_visual_(key_bindings),
          logger_(std::move(logger)), notice_(std::move(notice)) {
        if (logger_ == nullptr) {
            throw std::invalid_argument("Logger must not be null");
        }
    }

    void run() {
        while (!is_exit_requested_) {
            show_screen();

            std::optional<Command> command;

            try {
                command = command_reader_.read_command();
            }
            catch (const std::runtime_error&) {
                logger_->log(LogLevel::kProgramInfo,
                    "Input stream closed, the program is finishing");
                return;
            }

            if (!command.has_value()) {
                continue;
            }

            notice_.clear();

            if (game_.has_value()) {
                handle_game_command(*command);
            }
            else {
                handle_menu_command(*command);
            }
        }

        logger_->log(LogLevel::kProgramInfo, "The player exited the program");
    }

private:
    void show_screen() const {
        if (game_.has_value()) {
            game_visual_.show_game(game_->get_level(),
                game_->get_level_number(), notice_);
        }
        else {
            game_visual_.show_main_menu(level_generator_.get_mode_name(),
                notice_);
        }
    }

    void handle_menu_command(Command command) {
        switch (command) {
            case Command::kChoice1:
                start_new_game();
                break;
            case Command::kChoice2:
                load_game();
                break;
            case Command::kChoice3:
                is_exit_requested_ = true;
                break;
            default:
                break;
        }
    }

    void handle_game_command(Command command) {
        if (game_->is_finished()) {
            game_.reset();
            logger_->log(LogLevel::kProgramInfo,
                "The finished game was closed, returned to the menu");
            return;
        }


        switch (command) {
            case Command::kSwitchViewMode:
                game_visual_.switch_to_next_mode();
                return;
            case Command::kSaveGame:
                save_game();
                return;
            case Command::kLoadGame:
                load_game();
                return;
            case Command::kExitToMenu:
                game_.reset();
                notice_ = "You returned to the menu.";
                logger_->log(LogLevel::kProgramInfo,
                    "The player returned to the menu");
                return;
            default:
                break;
        }

        game_->process_command(command);

        if (game_->is_finished()) {
            notice_ = kGameOverNotice;
        }
    }

    void start_new_game() {
        try {
            game_ = Game<LevelGenerator>(level_generator_, logger_);
            logger_->log(LogLevel::kProgramInfo, "New game started in mode "
                + level_generator_.get_mode_name());
        }
        catch (const std::exception& error) {
            report_error(std::string("Cannot start a new game: ") + error.what());
        }
    }

    void save_game() {
        if (game_->get_level().get_state() != GameState::kPlayerTurn) {
            report_error("You can save the game only during your turn.");
            return;
        }

        try {
            save_manager_.save(game_->get_mode_name(),
                game_->get_level_number(), game_->get_level(), kSaveFilePath);

            notice_ = "Game saved.";
            logger_->log(LogLevel::kProgramInfo, std::string("Game saved to ")
                + kSaveFilePath + " (level "
                + std::to_string(game_->get_level_number()) + ")");
        }
        catch (const std::exception& error) {
            report_error(std::string("Cannot save the game: ") + error.what());
        }
    }

    void load_game() {
        logger_->log(LogLevel::kProgramInfo,
            std::string("Trying to load the game from ") + kSaveFilePath);

        if (game_.has_value()
            && (game_->get_level().get_state() != GameState::kPlayerTurn)) {
            report_error("You can load a game only during your turn.");
            return;
        }

        try {
            const SaveData save_data = save_manager_.load(kSaveFilePath);

            if (save_data.get_mode_name() != level_generator_.get_mode_name()) {
                throw std::runtime_error(
                    "the save file belongs to another game mode: "
                    + save_data.get_mode_name());
            }

            Game<LevelGenerator> loaded_game(level_generator_,
                save_data.get_level_number(), save_data.get_level(), logger_);

            game_ = std::move(loaded_game);

            notice_ = "Game loaded.";
            logger_->log(LogLevel::kProgramInfo, "Game loaded (level "
                + std::to_string(game_->get_level_number()) + ")");
        }
        catch (const std::exception& error) {
            report_error(std::string("Cannot load the game: ") + error.what());
        }
    }

    void report_error(const std::string& message) {
        notice_ = message;
        logger_->log(LogLevel::kProgramError, message);
    }

    
    static constexpr const char* kSaveFilePath = "savegame.txt";
    static constexpr const char* kGameOverNotice =
        "Game over. Press any control key to return to the menu.";

    LevelGenerator level_generator_;
    std::optional<Game<LevelGenerator>> game_;
    CommandReader command_reader_;
    Game_visual game_visual_;
    SaveManager save_manager_;
    std::shared_ptr<Logger> logger_;
    std::string notice_;
    bool is_exit_requested_ = false;
};

#endif