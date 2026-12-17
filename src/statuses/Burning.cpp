#include "Burning.h"

#include <stdexcept>

Burning::Burning(int duration, int damage)
	: remaining_turns_(duration),
	damage_per_turn_(damage) {

	if ((duration <= 0) || (damage <= 0)) {
		throw std::invalid_argument("Burning duration and damage must be positive");
	}
}

StatusType Burning::get_type() const {
	return StatusType::kBurning;
}

std::vector<int> Burning::get_parameters() const {
    return {remaining_turns_, damage_per_turn_};
}

void Burning::merge_statuses(const Status& another_status) {
	if (another_status.get_type() != StatusType::kBurning) {
		throw std::invalid_argument("Cannot merge different statuses");
	}

	const Burning& another_burning = static_cast<const Burning&>(another_status);

	remaining_turns_ += another_burning.remaining_turns_;
}

int Burning::apply_effect_at_beginning() {
	if (remaining_turns_ > 0) {
		return damage_per_turn_;
	}

	return 0;
}

void Burning::process_status_at_end() {
	if (remaining_turns_ > 0) {
		remaining_turns_--;
	}
}

bool Burning::is_expired() const {
	return remaining_turns_ <= 0;
}