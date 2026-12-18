#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include "Level.h"
#include "LevelParameters.h"
#include "GameModeNames.h"

#include <algorithm>
#include <string>


template <int LevelsCount>
class RandomLevelGenerator {
	static_assert(LevelsCount > 0, "Levels count must be positive");

public:
	Level create_level(int level_number, const Robot* carried_player) const {
		const int field_size = std::min(kStartFieldSize + kFieldGrowth * (level_number - 1),
			kMaxFieldSize);

		return Level(LevelParameters(level_number, field_size), carried_player);
	}

	std::string get_mode_name() const {
        return GameModeNames::kRandom;
    }

	bool has_next_level(int level_number) const {
		return level_number < LevelsCount;
	}

private:
	static constexpr int kStartFieldSize = 10;
	static constexpr int kFieldGrowth = 2;
	static constexpr int kMaxFieldSize = 20;
};

#endif