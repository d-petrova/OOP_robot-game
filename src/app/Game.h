#ifndef GAME_H
#define GAME_H

#include "Command.h"
#include "GameState.h"
#include "Level.h"
#include "Logger.h"
#include "LogLevel.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

template <typename LevelGenerator>
class Game {
public:
    Game(LevelGenerator level_generator, std::shared_ptr<Logger> logger)
        : level_generator_(std::move(level_generator)),
          level_number_(kFirstLevelNumber),
          level_(level_generator_.create_level(level_number_, nullptr)),
          logger_(std::move(logger)) {
        attach_logger();
        logger_->log(LogLevel::kGameInfo, "Level 1 started");
    }

    Game(LevelGenerator level_generator, int level_number, Level level,
        std::shared_ptr<Logger> logger)
        : level_generator_(std::move(level_generator)),
          level_number_(level_number),
          level_(std::move(level)),
          logger_(std::move(logger)) {
        if (!is_valid_level_number(level_number_)) {
            throw std::invalid_argument("Invalid level number for this game mode");
        }

        attach_logger();
        logger_->log(LogLevel::kGameInfo, "Game restored at level "
            + std::to_string(level_number_));
    }

    void process_command(Command command) {
        level_.process_command(command);

        if ((level_.get_state() == GameState::kPlayerWon)
            && level_generator_.has_next_level(level_number_)) {
            start_next_level();
        }
    }

    bool is_finished() const {
        return level_.is_finished();
    }

    const Level& get_level() const {
        return level_;
    }

    int get_level_number() const {
        return level_number_;
    }

    std::string get_mode_name() const {
        return level_generator_.get_mode_name();
    }

private:
    void start_next_level() {
        const Robot player = level_.create_player_copy();

        logger_->log(LogLevel::kGameInfo, "Level "
            + std::to_string(level_number_) + " completed");

        ++level_number_;
        level_ = level_generator_.create_level(level_number_, &player);
        attach_logger();

        logger_->log(LogLevel::kGameInfo, "Level "
            + std::to_string(level_number_) + " started");
    }

    void attach_logger() {
        if (logger_ == nullptr) {
            throw std::invalid_argument("Logger must not be null");
        }

        level_.set_logger(logger_);
    }

    bool is_valid_level_number(int level_number) const {
        if (level_number < kFirstLevelNumber) {
            return false;
        }

        return (level_number == kFirstLevelNumber)
            || level_generator_.has_next_level(level_number - 1);
    }

    static constexpr int kFirstLevelNumber = 1;

    LevelGenerator level_generator_;
    int level_number_;
    Level level_;
    std::shared_ptr<Logger> logger_;
};

#endif