#ifndef TURN_END_PROCESSOR_H
#define TURN_END_PROCESSOR_H

class TurnEndProcessor {
public:
	virtual ~TurnEndProcessor() = default;

	virtual void process_status_at_end() = 0;
};

#endif