#ifndef SLOWDOWN_H
#define SLOWDOWN_H

#include "Status.h"
#include "MovementBlocker.h"
#include "TurnEndProcessor.h"

class Slowdown : public Status, public MovementBlocker, public TurnEndProcessor {
public:
	Slowdown();
	explicit Slowdown(int remaining_turns);

	StatusType get_type() const override;
	std::vector<int> get_parameters() const override;
	void merge_statuses(const Status& another_status) override;

	bool is_blocks_movement() const override;

	void process_status_at_end() override;

	bool is_expired() const override;

private:
	int remaining_turns_;

	static const int kInitialDuration = 1;
};

#endif