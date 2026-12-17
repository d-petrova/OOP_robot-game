#ifndef HEALING_H
#define HEALING_H

#include "Ability.h"
#include "UpgradeCounter.h"

class Healing : public Ability {
public:
	Healing(int heal_amount_ability, int energy_cost);

	AbilityTargetType get_target_type() const override;
	int get_range() const override;
	bool can_upgrade() const override;
	int get_upgrade_count() const override;

	bool use(AbilityContext& context) override;
    void upgrade() override;

 	void set_heal_amount_ability(int heal_amount_ability);
	void set_energy_cost(int energy_cost);   
    int get_heal_amount_ability() const;
	int get_energy_cost() const override;
    const char* get_name() const override;

	AbilityType get_type() const override;

private:
	UpgradeCounter upgrade_counter_;
	int heal_amount_ability_;
	int energy_cost_;
    
    static const int kHealUpgradeAmount = 10;
};

#endif
