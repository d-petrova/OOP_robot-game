#include "LevelParameters.h"

#include <algorithm>
#include <stdexcept>

LevelParameters::LevelParameters(int level_number, int field_size)
	: field_size_(field_size) {
	if (level_number < 1) {
		throw std::invalid_argument("Level number must be positive");
	}

	const int passed_levels = level_number - 1;

	min_enemy_count_ = std::min(kBaseMinEnemyCount + passed_levels / kLevelsPerExtraEnemy,
		kMinEnemyCountLimit);

	max_enemy_count_ = std::min(kBaseMaxEnemyCount + passed_levels / kLevelsPerExtraEnemy,
		kMaxEnemyCountLimit);

	enemy_rank_ = level_number;
	enemy_stat_percent_ = kOneHundredPercent + kStatGrowthPercent * passed_levels;

	status_chance_percent_ = std::min(kBaseStatusChancePercent + kStatusChanceGrowthPercent * passed_levels,
		kMaxStatusChancePercent);
}

int LevelParameters::get_field_size() const {
	return field_size_;
}

int LevelParameters::get_min_enemy_count() const {
	return min_enemy_count_;
}

int LevelParameters::get_max_enemy_count() const {
	return max_enemy_count_;
}

int LevelParameters::get_enemy_rank() const {
	return enemy_rank_;
}

int LevelParameters::get_enemy_stat_percent() const {
	return enemy_stat_percent_;
}

int LevelParameters::get_status_chance_percent() const {
	return status_chance_percent_;
}