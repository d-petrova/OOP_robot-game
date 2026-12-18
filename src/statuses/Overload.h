#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "Status.h"
#include "AbilityBlocker.h"

class Overload : public Status, public AbilityBlocker {
    bool active_;

public:
	Overload();

	StatusType get_type() const override;
	std::vector<int> get_parameters() const override;
	void merge_statuses(const Status& another_status) override;

	bool is_blocks_ability() const override;

	bool is_expired() const override;

    void consume_ability_block() override;
};

#endif