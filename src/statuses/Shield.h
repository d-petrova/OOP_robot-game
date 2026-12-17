#ifndef SHIELD_H
#define SHIELD_H

#include "Status.h"
#include "DamageAbsorber.h"

class Shield : public Status, public DamageAbsorber {
public:
	explicit Shield(int shield_amount);

	StatusType get_type() const override;
	std::vector<int> get_parameters() const override;

	void merge_statuses(const Status& another_status) override;

    int damage_after_shield(int damage) override;
	bool is_expired() const override;

private:
	int shield_amount_;
};

#endif