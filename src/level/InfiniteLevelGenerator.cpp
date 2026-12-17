#include "InfiniteLevelGenerator.h"
#include "LevelParameters.h"


Level InfiniteLevelGenerator::create_level(int level_number,
    const Robot* carried_player) const {
    return Level(LevelParameters(level_number, kFieldSize), carried_player);
}

std::string InfiniteLevelGenerator::get_mode_name() const {
    return GameModeNames::kInfinite;
}

bool InfiniteLevelGenerator::has_next_level(int /*level_number*/) const {
    return true;
}