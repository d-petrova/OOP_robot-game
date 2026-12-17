
#ifndef ABILITY_CONTEXT_H
#define ABILITY_CONTEXT_H

#include <vector>

class Robot;
class Game_field;
class Position;

class AbilityContext {
public:
	AbilityContext(
		Robot& robot,
		std::vector<Robot>& robots,
		Game_field& game_field,
		const Position* target_position = nullptr,
		Robot* target_robot = nullptr
	);

	Robot& get_robot() const;
	std::vector<Robot>& get_robots() const;
	Game_field& get_game_field() const;
	const Position* get_target_position() const;
	Robot* get_target_robot() const;
    bool belongs_to(const Robot& robot) const;

private:
	Robot& robot_;
	std::vector<Robot>& robots_;
	Game_field& game_field_;
	const Position* target_position_;
	Robot* target_robot_;
};

#endif
