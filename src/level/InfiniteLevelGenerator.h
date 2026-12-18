#ifndef INFINITE_LEVEL_GENERATOR_H
#define INFINITE_LEVEL_GENERATOR_H

#include "Level.h"
#include "GameModeNames.h"
#include <string>


class InfiniteLevelGenerator {
public:
    Level create_level(int level_number, const Robot* carried_player) const;

    std::string get_mode_name() const;
    bool has_next_level(int level_number) const;

private:
    static constexpr int kFieldSize = 20;
};

#endif