#ifndef LEVEL_LAYOUT_H
#define LEVEL_LAYOUT_H

#include "EnemyAbilityType.h"
#include "Position.h"
#include "Status.h"

#include <vector>


class LevelLayout {
public:
	struct CellSpec {
		bool walkable;
		int movement_cost;
	};

	struct StatusSpec {
		Position position;
		StatusType type;
	};

	struct EnemySpec {
		Position position;
		int rank;
		EnemyAbilityType ability_type;
	};

	LevelLayout(std::vector<std::vector<CellSpec>> cells,
		const Position& player_position);

	void add_status(const Position& position, StatusType type);
	void add_enemy(const Position& position, int rank, EnemyAbilityType ability_type);

	int get_width() const;
	int get_height() const;
	const CellSpec& get_cell(int row, int column) const;
	const Position& get_player_position() const;
	const std::vector<StatusSpec>& get_statuses() const;
	const std::vector<EnemySpec>& get_enemies() const;

private:
	void validate_walkable_position(const Position& position) const;
	bool is_robot_at(const Position& position) const;
	int count_statuses_at(const Position& position) const;

	static constexpr int kMaxStatusesPerSquare = 2;

	std::vector<std::vector<CellSpec>> cells_;
	Position player_position_;
	std::vector<StatusSpec> statuses_;
	std::vector<EnemySpec> enemies_;
};

#endif