#include "Strike_long_range.h"

#include "AbilityContext.h"
#include "Robot.h"
#include "Position.h"

#include <cstdlib>
#include <stdexcept>

Strike_long_range::Strike_long_range(int damage, int energy_cost)
	: damage_(0),
	  energy_cost_(0) {
	set_damage(damage);
	set_energy_cost(energy_cost);
}

void Strike_long_range::set_damage(int damage) {
	if (damage <= 0) {
		throw std::invalid_argument("Invalid damage");
	}

	damage_ = damage;
}

void Strike_long_range::set_energy_cost(int energy_cost) {
	if (energy_cost <= 0) {
		throw std::invalid_argument("Invalid energy cost");
	}

	energy_cost_ = energy_cost;
}

int Strike_long_range::get_damage() const {
	return damage_;
}

int Strike_long_range::get_energy_cost() const {
	return energy_cost_;
}

const char* Strike_long_range::get_name() const {
    return "Strike Long Range";
}

AbilityTargetType Strike_long_range::get_target_type() const {
	return AbilityTargetType::kRobot;
}

int Strike_long_range::get_range() const {
	return kAttackRadius;
}

int Strike_long_range::get_upgrade_count() const {
	return upgrade_counter_.get_count();
}

AbilityType Strike_long_range::get_type() const {
    return AbilityType::kStrikeLongRange;
}

bool Strike_long_range::can_upgrade() const {
	return upgrade_counter_.can_increase();
}

bool Strike_long_range::use(AbilityContext& context) {
	Robot* target = context.get_target_robot();

	if (target == nullptr) {
		return false;
	}

	Robot& attacker = context.get_robot();

	if ((target == &attacker) ||
		(target->get_enemy() == attacker.get_enemy()) ||
		(target->get_cur_health() <= 0)) {
		return false;
	}

	const Position& attacker_position = attacker.get_position();
	const Position& target_position = target->get_position();

	int distance_x = std::abs(attacker_position.get_coord_x() - target_position.get_coord_x());

	int distance_y = std::abs(attacker_position.get_coord_y() - target_position.get_coord_y());

	int distance = distance_x;

	if (distance_y > distance) {
		distance = distance_y;
	}

	if (distance > kAttackRadius) {
		return false;
	}

	attacker.act_with_robots(*target, damage_);

	return true;
}

void Strike_long_range::upgrade() {
	if (!upgrade_counter_.increase()) {
		return;
	}

	set_damage(damage_ + kDamageUpgradeAmount);
}
