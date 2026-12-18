#include "UpgradeCounter.h"

bool UpgradeCounter::increase() {
	if (count_ >= kMaxCount) {
		return false;
	}

	count_++;
	return true;
}

bool UpgradeCounter::can_increase() const {
	return count_ < kMaxCount;
}

int UpgradeCounter::get_count() const {
	return count_;
}