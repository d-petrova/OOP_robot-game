#ifndef BURNING_H
#define BURNING_H

#include "Status.h"
#include "DamageOverTime.h"
#include "TurnEndProcessor.h"

class Burning : public Status, public DamageOverTime, public TurnEndProcessor {
public:
	explicit Burning(int duration, int damage);

	StatusType get_type() const override;
	std::vector<int> get_parameters() const override;
	void merge_statuses(const Status& another_status) override;

	int apply_effect_at_beginning() override;

	void process_status_at_end() override;

	bool is_expired() const override;

private:
	int remaining_turns_;
	int damage_per_turn_;
};

#endif