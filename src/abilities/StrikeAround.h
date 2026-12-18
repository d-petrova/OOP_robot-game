#ifndef STRIKE_AROUND_H
#define STRIKE_AROUND_H

#include "Ability.h"
#include "UpgradeCounter.h"

class StrikeAround : public Ability {
public:
	StrikeAround(int energy_cost);

	void set_radius(int radius);
	void set_energy_cost(int energy_cost);

	AbilityTargetType get_target_type() const override;
	int get_range() const override;
	int get_upgrade_count() const override;
	int get_radius() const;
	int get_energy_cost() const override;
    const char* get_name() const override;
	AbilityType get_type() const override;
	bool can_upgrade() const override;

	bool use(AbilityContext& context) override;
	void upgrade() override;

private:
	int radius_;
	int energy_cost_;
	UpgradeCounter upgrade_counter_;

	static const int kRadiusUpgradeAmount = 1;
};

#endif
