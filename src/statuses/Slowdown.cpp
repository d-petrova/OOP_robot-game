#include "Slowdown.h"

#include <stdexcept>

Slowdown::Slowdown()
    : Slowdown(kInitialDuration) {
}

Slowdown::Slowdown(int remaining_turns)
    : remaining_turns_(remaining_turns) {
    if (remaining_turns <= 0) {
        throw std::invalid_argument("Slowdown duration must be positive");
    }
}

StatusType Slowdown::get_type() const {
	return StatusType::kSlowdown;
}

std::vector<int> Slowdown::get_parameters() const {
    return {remaining_turns_};
}

void Slowdown::merge_statuses(const Status& another_status) {
	if (another_status.get_type() != StatusType::kSlowdown) {
		throw std::invalid_argument("Cannot merge different statuses");
	}

	const Slowdown& another_slowdown = static_cast<const Slowdown&>(another_status);

	remaining_turns_ += another_slowdown.remaining_turns_;
}

bool Slowdown::is_blocks_movement() const {
	return remaining_turns_ > 0;
}

void Slowdown::process_status_at_end() {
	if (remaining_turns_ > 0) {
		remaining_turns_--;
	}
}

bool Slowdown::is_expired() const {
	return remaining_turns_ <= 0;
}