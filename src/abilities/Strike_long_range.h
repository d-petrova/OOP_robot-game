#ifndef STRIKE_LONG_RANGE_H
#define STRIKE_LONG_RANGE_H

#include "Ability.h"
#include "UpgradeCounter.h"

class Strike_long_range : public Ability {
public:
	Strike_long_range(int damage, int energy_cost);

	void set_damage(int damage);
	void set_energy_cost(int energy_cost);

	AbilityTargetType get_target_type() const override;
	int get_range() const override;
	int get_upgrade_count() const override;
	int get_damage() const;
	int get_energy_cost() const override;
    const char* get_name() const override;
	AbilityType get_type() const override;
	bool can_upgrade() const override;

	bool use(AbilityContext& context) override;
	void upgrade() override;

private:
	int damage_;
	int energy_cost_;
	UpgradeCounter upgrade_counter_;

	static const int kAttackRadius = 3;
	static const int kDamageUpgradeAmount = 10;
};

#endif
