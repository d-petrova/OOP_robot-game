#ifndef MOVEMENT_BLOCKER_H
#define MOVEMENT_BLOCKER_H

class MovementBlocker {
public:
	virtual ~MovementBlocker() = default;

	virtual bool is_blocks_movement() const = 0;
};

#endif