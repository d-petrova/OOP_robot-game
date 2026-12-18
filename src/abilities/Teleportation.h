#ifndef TELEPORTATION_H
#define TELEPORTATION_H

#include "Ability.h"
#include "UpgradeCounter.h"

class Teleportation : public Ability {
public:
	Teleportation(int energy_cost);

	void set_energy_cost(int energy_cost);
	void set_radius(int radius);

	AbilityTargetType get_target_type() const override;
	int get_range() const override;
	int get_energy_cost() const override;
	int get_upgrade_count() const override;
	int get_radius() const;
    const char* get_name() const override;
	AbilityType get_type() const override;
	bool can_upgrade() const override;


	bool use(AbilityContext& context) override;
	void upgrade() override;

private:
	int energy_cost_;
	int radius_;
	UpgradeCounter upgrade_counter_;

	static const int kInitialRadius = 5;
	static const int kEnergyCostReductionAmount = 3;
};

#endif
