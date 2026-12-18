#include "Healing.h"

#include "AbilityContext.h"
#include "Robot.h"

#include <stdexcept>


Healing::Healing(int heal_amount_ability, int energy_cost)
	: heal_amount_ability_(0),
	  energy_cost_(0) {
    set_heal_amount_ability(heal_amount_ability);
	set_energy_cost(energy_cost);
}


void Healing::set_heal_amount_ability(int heal_amount_ability) {
	if (heal_amount_ability <= 0) {
		throw std::invalid_argument("Invalid healing amount");
	}

	heal_amount_ability_ = heal_amount_ability;
}

void Healing::set_energy_cost(int energy_cost) {
	if (energy_cost <= 0) {
		throw std::invalid_argument("Invalid energy cost");
	}

	energy_cost_ = energy_cost;
}

int Healing::get_heal_amount_ability() const {
	return heal_amount_ability_;
}

int Healing::get_energy_cost() const {
	return energy_cost_;
}

const char* Healing::get_name() const {
    return "Healing";
}

AbilityTargetType Healing::get_target_type() const {
	return AbilityTargetType::kNone;
}

int Healing::get_range() const {
	return 0;
}

int Healing::get_upgrade_count() const {
	return upgrade_counter_.get_count();
}

AbilityType Healing::get_type() const {
    return AbilityType::kHealing;
}

bool Healing::use(AbilityContext& context) {
	Robot& robot = context.get_robot();

	return robot.restore_health(heal_amount_ability_) > 0;
}


void Healing::upgrade() {
	if (!upgrade_counter_.increase()) {
		return;
	}

	set_heal_amount_ability(heal_amount_ability_ + kHealUpgradeAmount);
}

bool Healing::can_upgrade() const {
	return upgrade_counter_.can_increase();
}
