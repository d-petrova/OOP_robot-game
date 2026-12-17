#include "Overload.h"

#include <stdexcept>

Overload::Overload()
	: active_(true) {
}

StatusType Overload::get_type() const {
	return StatusType::kOverload;
}

std::vector<int> Overload::get_parameters() const {
    return {};
}

void Overload::merge_statuses(const Status& another_status) {
	if (another_status.get_type() != StatusType::kOverload) {
		throw std::invalid_argument("Cannot merge different statuses");
	}
}

bool Overload::is_blocks_ability() const {
	return active_;
}


bool Overload::is_expired() const {
	return !active_;
}


void Overload::consume_ability_block() {
	active_ = false;
}