
#include "StrikeAround.h"

#include "AbilityContext.h"
#include "Robot.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

StrikeAround::StrikeAround(int energy_cost)
	: radius_(1),
	  energy_cost_(0) {
	set_energy_cost(energy_cost);
}

void StrikeAround::set_radius(int radius) {
	if (radius <= 0) {
		throw std::invalid_argument("Invalid strike radius");
	}

	radius_ = radius;
}

void StrikeAround::set_energy_cost(int energy_cost) {
	if (energy_cost <= 0) {
		throw std::invalid_argument("Invalid energy cost");
	}

	energy_cost_ = energy_cost;
}

AbilityTargetType StrikeAround::get_target_type() const {
	return AbilityTargetType::kNone;
}

int StrikeAround::get_range() const {
	return radius_;
}

int StrikeAround::get_radius() const {
	return radius_;
}

int StrikeAround::get_energy_cost() const {
	return energy_cost_;
}

const char* StrikeAround::get_name() const {
    return "Strike Around";
}

int StrikeAround::get_upgrade_count() const {
	return upgrade_counter_.get_count();
}

AbilityType StrikeAround::get_type() const {
    return AbilityType::kStrikeAround;
}

bool StrikeAround::can_upgrade() const {
	return upgrade_counter_.can_increase();
}

bool StrikeAround::use(AbilityContext& context) {
	Robot& attacker = context.get_robot();
	std::vector<Robot>& robots = context.get_robots();

	const Position& attacker_position = attacker.get_position();

	int attacker_x = attacker_position.get_coord_x();
	int attacker_y = attacker_position.get_coord_y();

	bool hit_any_robot = false;

	for (Robot& another_robot : robots) {
		if (&another_robot == &attacker) {
			continue;
		}

		if (another_robot.get_enemy() == attacker.get_enemy()) {
			continue;
		}

		if (another_robot.get_cur_health() <= 0) {
			continue;
		}

		const Position& target_position = another_robot.get_position();

		int distance_x = std::abs(attacker_x - target_position.get_coord_x());

		int distance_y = std::abs(attacker_y - target_position.get_coord_y());

		int distance = std::max(distance_x, distance_y);

		if (distance <= radius_) {
			attacker.act_with_robots(another_robot, attacker.get_attack_indicator());
			hit_any_robot = true;
		}
	}

	return hit_any_robot;
}


void StrikeAround::upgrade() {
	if (!upgrade_counter_.increase()) {
		return;
	}

	set_radius(radius_ + kRadiusUpgradeAmount);
}