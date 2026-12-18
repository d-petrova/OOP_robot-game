#ifndef STATUS_H
#define STATUS_H

#include <vector>


enum class StatusType {
	kSlowdown,
	kOverload,
	kBurning,
	kShield
};

class Status {
public:
	virtual ~Status() = default;

	virtual StatusType get_type() const = 0;
	virtual void merge_statuses(const Status& another_status) = 0;
	virtual bool is_expired() const = 0;

	virtual std::vector<int> get_parameters() const = 0;
};

#endif