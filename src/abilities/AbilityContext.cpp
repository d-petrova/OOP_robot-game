#include "AbilityContext.h"


AbilityContext::AbilityContext(Robot& robot,
	std::vector<Robot>& robots,
	Game_field& game_field,
	const Position* target_position,
	Robot* target_robot)
	: robot_(robot),
	  robots_(robots),
	  game_field_(game_field),
	  target_position_(target_position),
	  target_robot_(target_robot) {
}

Robot& AbilityContext::get_robot() const {
	return robot_;
}

std::vector<Robot>& AbilityContext::get_robots() const {
	return robots_;
}

Game_field& AbilityContext::get_game_field() const {
	return game_field_;
}

const Position* AbilityContext::get_target_position() const {
	return target_position_;
}

Robot* AbilityContext::get_target_robot() const {
	return target_robot_;
}

bool AbilityContext::belongs_to(const Robot& robot) const {
	return &robot_ == &robot;
}