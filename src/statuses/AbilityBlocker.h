#ifndef ABILITY_BLOCKER_H
#define ABILITY_BLOCKER_H

class AbilityBlocker {
public:
	virtual ~AbilityBlocker() = default;

	virtual bool is_blocks_ability() const = 0;
	virtual void consume_ability_block() = 0;
};

#endif