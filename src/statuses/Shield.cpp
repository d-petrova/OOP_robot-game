#include "Shield.h"

#include <stdexcept>

Shield::Shield(int shield_amount)
	: shield_amount_(shield_amount) {

	if (shield_amount <= 0) {
		throw std::invalid_argument("Shield amount must be positive");
	}
}

StatusType Shield::get_type() const {
	return StatusType::kShield;
}

std::vector<int> Shield::get_parameters() const {
    return {shield_amount_};
}

void Shield::merge_statuses(const Status& another_status) {
	if (another_status.get_type() != StatusType::kShield) {
		throw std::invalid_argument("Cannot merge different statuses");
	}

	const Shield& another_shield = static_cast<const Shield&>(another_status);

	shield_amount_ += another_shield.shield_amount_;
}

int Shield::damage_after_shield(int damage) {
	if ((damage <= 0) || (shield_amount_ <= 0)) {
		return damage;
	}

	if (damage >= shield_amount_) {
		int remaining_damage = damage - shield_amount_;
		shield_amount_ = 0;

		return remaining_damage;
	}

	shield_amount_ -= damage;

	return 0;
}

bool Shield::is_expired() const {
	return shield_amount_ <= 0;
}