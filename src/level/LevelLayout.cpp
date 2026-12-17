#include "LevelLayout.h"

#include <stdexcept>
#include <utility>

LevelLayout::LevelLayout(std::vector<std::vector<CellSpec>> cells,
	const Position& player_position)
	: cells_(std::move(cells)),
	  player_position_(player_position) {
	if (cells_.empty() || cells_[0].empty()) {
		throw std::invalid_argument("Level map must not be empty");
	}

	for (const std::vector<CellSpec>& row : cells_) {
		if (row.size() != cells_[0].size()) {
			throw std::invalid_argument("All map rows must have the same length");
		}

		for (const CellSpec& cell : row) {
			if (cell.movement_cost <= 0) {
				throw std::invalid_argument("Movement cost must be positive");
			}
		}
	}

	validate_walkable_position(player_position_);
}

void LevelLayout::add_status(const Position& position, StatusType type) {
	validate_walkable_position(position);

	if (count_statuses_at(position) >= kMaxStatusesPerSquare) {
		throw std::invalid_argument("Too many statuses on one square");
	}

	statuses_.push_back(StatusSpec{position, type});
}

void LevelLayout::add_enemy(const Position& position, int rank,
	EnemyAbilityType ability_type) {
	validate_walkable_position(position);

	if (rank < 1) {
		throw std::invalid_argument("Enemy rank must be positive");
	}

	if (is_robot_at(position)) {
		throw std::invalid_argument("Square is already occupied by a robot");
	}

	enemies_.push_back(EnemySpec{position, rank, ability_type});
}

int LevelLayout::get_width() const {
	return static_cast<int>(cells_[0].size());
}

int LevelLayout::get_height() const {
	return static_cast<int>(cells_.size());
}

const LevelLayout::CellSpec& LevelLayout::get_cell(int row, int column) const {
	return cells_.at(row).at(column);
}

const Position& LevelLayout::get_player_position() const {
	return player_position_;
}

const std::vector<LevelLayout::StatusSpec>& LevelLayout::get_statuses() const {
	return statuses_;
}

const std::vector<LevelLayout::EnemySpec>& LevelLayout::get_enemies() const {
	return enemies_;
}

void LevelLayout::validate_walkable_position(const Position& position) const {
	const int column = position.get_coord_x();
	const int row = position.get_coord_y();
	
	if ((column < 0) || (column >= get_width()) || (row < 0) || (row >= get_height())) {
		throw std::invalid_argument("Position is outside the field");
	}
	if (!get_cell(row, column).walkable) {
		throw std::invalid_argument("Position is not walkable");
	}
}

bool LevelLayout::is_robot_at(const Position& position) const {
	if (position == player_position_) {
		return true;
	}

	for (const EnemySpec& enemy : enemies_) {
		if (position == enemy.position) {
			return true;
		}
	}

	return false;
}

int LevelLayout::count_statuses_at(const Position& position) const {
	int count = 0;

	for (const StatusSpec& status : statuses_) {
		if (position == status.position) {
			++count;
		}
	}

	return count;
}