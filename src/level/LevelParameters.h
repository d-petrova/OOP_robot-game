#ifndef LEVEL_PARAMETERS_H
#define LEVEL_PARAMETERS_H


class LevelParameters {
public:
	LevelParameters(int level_number, int field_size);

	int get_field_size() const;
	int get_min_enemy_count() const;
	int get_max_enemy_count() const;
	int get_enemy_rank() const;
	int get_enemy_stat_percent() const;
	int get_status_chance_percent() const;

private:
	int field_size_;
	int min_enemy_count_;
	int max_enemy_count_;
	int enemy_rank_;
	int enemy_stat_percent_;
	int status_chance_percent_;

	static constexpr int kBaseMinEnemyCount = 3;
	static constexpr int kBaseMaxEnemyCount = 6;
	static constexpr int kMinEnemyCountLimit = 6;
	static constexpr int kMaxEnemyCountLimit = 8;
	static constexpr int kLevelsPerExtraEnemy = 2;

	static constexpr int kOneHundredPercent = 100;
	static constexpr int kStatGrowthPercent = 10;

	static constexpr int kBaseStatusChancePercent = 20;
	static constexpr int kStatusChanceGrowthPercent = 5;
	static constexpr int kMaxStatusChancePercent = 60;
};

#endif