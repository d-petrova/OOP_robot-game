#include "Teleportation.h"
#include "Status.h"
#include "AbilityContext.h"
#include "Game_field.h"
#include "Robot.h"
#include "Position.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <memory>
#include <utility>

Teleportation::Teleportation(int energy_cost)
	: energy_cost_(0),
	  radius_(kInitialRadius) {
	set_energy_cost(energy_cost);
}


void Teleportation::set_energy_cost(int energy_cost) {
	if (energy_cost <= 0) {
		throw std::invalid_argument("Invalid energy cost");
	}

	energy_cost_ = energy_cost;
}

void Teleportation::set_radius(int radius) {
	if (radius <= 0) {
		throw std::invalid_argument("Invalid teleportation radius");
	}

	radius_ = radius;
}

AbilityTargetType Teleportation::get_target_type() const {
	return AbilityTargetType::kPosition;
}

int Teleportation::get_range() const {
	return radius_;
}

int Teleportation::get_upgrade_count() const {
	return upgrade_counter_.get_count();
}

int Teleportation::get_energy_cost() const {
	return energy_cost_;
}

const char* Teleportation::get_name() const {
    return "Teleportation";
}

int Teleportation::get_radius() const {
	return radius_;
}

AbilityType Teleportation::get_type() const {
    return AbilityType::kTeleportation;
}

bool Teleportation::can_upgrade() const {
	return upgrade_counter_.can_increase();
}

bool Teleportation::use(AbilityContext& context) {
	const Position* target_position = context.get_target_position();

	if (target_position == nullptr) {
		return false;
	}

	Robot& robot = context.get_robot();

	const Position& current_position = robot.get_position();

	int distance_x = std::abs(current_position.get_coord_x() -
		target_position->get_coord_x());

	int distance_y = std::abs(current_position.get_coord_y() -
		target_position->get_coord_y());

	int distance = std::max(distance_x, distance_y);

	if (distance > radius_) {
		return false;
	}

    Game_field& game_field = context.get_game_field();

    int target_x = target_position->get_coord_x();
    int target_y = target_position->get_coord_y();

    if ((target_x < 0) || (target_x >= game_field.get_width()) ||
	    (target_y < 0) || (target_y >= game_field.get_height())) {
	    return false;
    }
     
    if (!game_field.get_square(target_y, target_x).get_walkable()) {
	    return false;
    }


    std::vector<Robot>& robots = context.get_robots();

    for (const Robot& another_robot : robots) {
	    if (&another_robot == &robot) {
		    continue;
	    }

	    const Position& another_position = another_robot.get_position();
         
	    if ((another_position.get_coord_x() == target_x) &&
		    (another_position.get_coord_y() == target_y)) {
		    return false;
	    }
    }
    
    
    robot.set_position(*target_position);

	std::shared_ptr<Status> status = game_field.get_square(target_y, target_x)
        .take_random_status_to_square();

	robot.add_status(std::move(status));

    return true;
}

void Teleportation::upgrade() {
	if (!upgrade_counter_.increase()) {
		return;
	}

	set_energy_cost(energy_cost_ - kEnergyCostReductionAmount);
}