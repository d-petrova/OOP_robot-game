#include "Level.h"
#include <random>
#include <cstdlib>
#include <stdexcept>
#include <memory>
#include <string>
#include <cstddef>
#include <utility>


Level::Level(const LevelParameters& parameters, const Robot* carried_player)
    : game_field_(parameters.get_field_size(), parameters.get_field_size(),
          parameters.get_status_chance_percent()) {
    initialize_random_robots(parameters, carried_player);
    start(carried_player);
}

Level::Level(const LevelLayout& layout, const Robot* carried_player)
    : game_field_(layout) {
    initialize_layout_robots(layout, carried_player);
    start(carried_player);
}

Level::Level(Game_field game_field, std::vector<Robot> robots)
    : game_field_(std::move(game_field)),
      robots_(std::move(robots)) {
    validate_restored_state();
    state_ = GameState::kPlayerTurn;
}

Position Level::generate_robot_position() {
    std::random_device random_device;
    std::mt19937 generator(random_device());

    std::uniform_int_distribution<int> x_distribution(0, game_field_.get_width() - 1);

    std::uniform_int_distribution<int> y_distribution(0, game_field_.get_height() - 1);

    const int kMaxAttempts = 1000;

    for (int attempt = 0; attempt < kMaxAttempts; ++attempt) {
        int x = x_distribution(generator);
        int y = y_distribution(generator);

        Position position(x, y);

        if (game_field_.get_square(y, x).get_walkable()
            && is_position_available(position)) {
            return position;
        }
    }

    throw std::runtime_error("Unable to find a suitable position for robot");
}

void Level::create_robot(int max_health, int max_energy, int attack_indicator,
    	int rank_up_experience, bool enemy, int heal_amount, int speed,
    	const Position& position) {
    add_robot(Robot(max_health, max_energy, attack_indicator,
        rank_up_experience, enemy, heal_amount, position, speed));
}

void Level::add_robot(Robot robot) {
    robots_.push_back(std::move(robot));
}

bool Level::is_position_available(const Position& position) const {
    for (const Robot& robot : robots_) {
        int x_difference = std::abs(position.get_coord_x() - robot.get_position().get_coord_x());
        int y_difference = std::abs(position.get_coord_y() - robot.get_position().get_coord_y());

        if (x_difference <= 2 && y_difference <= 2){
            return false;
        }
    }

    return true;
}

Robot* Level::find_enemy_at(const Robot& attacker, const Position& position) {
	for (Robot& another_robot : robots_) {
		if ((&another_robot != &attacker) &&
			(another_robot.get_enemy() != attacker.get_enemy()) &&
			(another_robot.get_cur_health() > 0) &&
			(another_robot.get_position().get_coord_x() == position.get_coord_x()) &&
			(another_robot.get_position().get_coord_y() == position.get_coord_y())) {
			return &another_robot;
		}
	}

	return nullptr;
}


void Level::move_robot(int robot_index, int direction_x, int direction_y) {
    if ((robot_index < 0) || (robot_index >= static_cast<int>(robots_.size()))) {
        throw std::out_of_range("Invalid robot index");
    }

    const Position start_position = robots_[robot_index].get_position();

    Movement movement;

    const MovementResult result = movement.move_robot(robots_[robot_index],
        direction_x, direction_y, game_field_, robots_);

    log_movement(robot_index, direction_x, direction_y, start_position, result);
}


bool Level::alive_enemies_verification() const {
    for (int i = 1; i < robots_.size(); ++i) {
        if (robots_[i].get_cur_health() > 0) {
            return true;
        }
    }

    return false;
}

bool Level::alive_player_verification() const {
    return robots_[0].get_cur_health() > 0;
}


void Level::get_direction_coordinates(Direction direction,
    int& direction_x, int& direction_y) const {
    direction_x = 0;
    direction_y = 0;

    if (direction == Direction::kUp) {
        direction_y = -1;
    } else if (direction == Direction::kDown) {
        direction_y = 1;
    } else if (direction == Direction::kLeft) {
        direction_x = -1;
    } else if (direction == Direction::kRight) {
        direction_x = 1;
    }
}

std::string Level::get_robot_name(const Robot& robot) const {
    if (&robot == &get_player()) {
        return "Player";
    }

    for (std::size_t i = kFirstEnemyIndex; i < robots_.size(); ++i) {
        if (&robots_[i] == &robot) {
            return "Enemy " + std::to_string(i);
        }
    }

    return "Unknown robot";
}

std::string Level::get_position_text(const Position& position) const {
    return "(" + std::to_string(position.get_coord_x()) + ", "
        + std::to_string(position.get_coord_y()) + ")";
}

std::string Level::get_direction_text(int direction_x, int direction_y) const {
    if (direction_y < 0) {
        return "up";
    }

    if (direction_y > 0) {
        return "down";
    }

    if (direction_x < 0) {
        return "left";
    }

    return "right";
}

std::string Level::get_failure_reason(AbilityUseResult result) const {
    switch (result) {
        case AbilityUseResult::kBlockedByOverload:
            return "the ability is blocked by Overload";
        case AbilityUseResult::kNotEnoughEnergy:
            return "not enough energy";
        case AbilityUseResult::kInvalidTarget:
            return "invalid target";
        case AbilityUseResult::kUsed:
            break;
    }

    
    return "unknown reason";
}

AbilityUseResult Level::use_robot_ability(Robot& robot, Ability& ability,
    const Position& target_position, Robot* target_robot) {
    AbilityContext context(robot, robots_, game_field_,
        &target_position, target_robot);

    const AbilityUseResult result = robot.use_ability(ability, context);

    log_ability_use(robot, ability, target_position, target_robot, result);

    return result;
}



void Level::enemies_turn() {
	std::random_device random_device;
	std::mt19937 generator(random_device());

	std::uniform_int_distribution<int> ability_chance(1, 100);
	std::uniform_int_distribution<int> direction_distribution(
		0, static_cast<int>(Direction::kRight));
	std::uniform_int_distribution<int> distance_distribution(1, 5);

	for (std::size_t i = kFirstEnemyIndex; i < robots_.size(); ++i) {
		Robot& enemy = robots_[i];

		if (enemy.get_cur_health() <= 0) {
			continue;
		}

		enemy.apply_status_effects_at_beginning();

		if (enemy.get_cur_health() <= 0) {
			enemy.process_statuses_at_end();
			continue;
		}

		bool ability_turn = (enemy.get_abilities_count() > 0) &&
			(ability_chance(generator) <= 30);

		if (ability_turn) {
			Ability* ability = enemy.get_ability(0);

			if (ability != nullptr) {
				if (ability->get_target_type() == AbilityTargetType::kPosition) {
					Direction direction = static_cast<Direction>(
						direction_distribution(generator)
					);

					int direction_x = 0;
					int direction_y = 0;

					get_direction_coordinates(direction, direction_x, direction_y);

					int distance = distance_distribution(generator);

					int target_x = enemy.get_position().get_coord_x() +
						direction_x * distance;

					int target_y = enemy.get_position().get_coord_y() +
						direction_y * distance;

					Position target_position(target_x, target_y);

					use_robot_ability(enemy, *ability, target_position);
				}
				else {
					use_robot_ability(enemy, *ability, enemy.get_position());
				}
			}
		}
		else if (!enemy.is_movement_blocked()) {
			Direction direction = static_cast<Direction>(
				direction_distribution(generator)
			);

			int direction_x = 0;
			int direction_y = 0;

			get_direction_coordinates(direction, direction_x, direction_y);

			move_robot(static_cast<int>(i), direction_x, direction_y);
		}

		enemy.process_statuses_at_end();
	}
}


void Level::restore_robots_energy() {
    for (int i = 0; i < robots_.size(); ++i) {
        robots_[i].restore_energy(kEnergyRestoreAmount);
    }
}

bool Level::player_has_ability(AbilityType ability_type) const {
    const Robot& player = get_player();

    for (int i = 0; i < player.get_abilities_count(); ++i) {
        if (player.get_ability(i)->get_type() == ability_type) {
            return true;
        }
    }

    return false;
}

void Level::add_message(const std::string& message) {
	messages_.push_back(message);
}

void Level::process_command(Command command) {
	messages_.clear();

	switch (state_) {
		case GameState::kChoosingInitialAbility:
			handle_initial_ability_choice(command);
			break;
		case GameState::kPlayerTurn:
			handle_player_turn_command(command);
			break;
		case GameState::kChoosingAbility:
			handle_ability_choice(command);
			break;
		case GameState::kChoosingTargetDirection:
			handle_target_direction(command);
			break;
		case GameState::kChoosingTargetDistance:
			handle_target_distance(command);
			break;
		case GameState::kChoosingRankUpReward:
			handle_rank_up_reward_choice(command);
			break;
		case GameState::kChoosingAbilityToUpgrade:
			handle_upgrade_choice(command);
			break;
		case GameState::kPlayerWon:
		case GameState::kPlayerLost:
			break;
	}
}

GameState Level::get_state() const {
	return state_;
}

bool Level::is_finished() const {
	return (state_ == GameState::kPlayerWon)
		|| (state_ == GameState::kPlayerLost);
}

const Game_field& Level::get_game_field() const {
	return game_field_;
}

const std::vector<Robot>& Level::get_robots() const {
	return robots_;
}

const std::vector<std::string>& Level::get_menu_options() const {
	return menu_options_;
}

const std::vector<std::string>& Level::get_messages() const {
	return messages_;
}

int Level::get_selected_ability_range() const {
	const Ability* ability = get_player().get_ability(selected_ability_index_);

	if (ability == nullptr) {
		return 0;
	}

	return ability->get_range();
}

Robot& Level::get_player() {
	return robots_[kFirstPlayerIndex];
}

const Robot& Level::get_player() const {
	return robots_[kFirstPlayerIndex];
}

int Level::get_choice_index(Command command) const {
	const int first_choice = static_cast<int>(Command::kChoice1);
	const int last_choice = static_cast<int>(Command::kChoice5);
	const int command_number = static_cast<int>(command);

	if ((command_number < first_choice) || (command_number > last_choice)) {
		return -1;
	}

	return command_number - first_choice;
}

bool Level::get_direction_from_command(Command command,
	Direction& direction) const {
	switch (command) {
		case Command::kMoveUp:
			direction = Direction::kUp;
			return true;
		case Command::kMoveDown:
			direction = Direction::kDown;
			return true;
		case Command::kMoveLeft:
			direction = Direction::kLeft;
			return true;
		case Command::kMoveRight:
			direction = Direction::kRight;
			return true;
		default:
			return false;
	}
}

bool Level::has_upgradeable_ability() const {
	const Robot& player = get_player();

	for (int i = 0; i < player.get_abilities_count(); ++i) {
		if (player.get_ability(i)->can_upgrade()) {
			return true;
		}
	}

	return false;
}

void Level::handle_initial_ability_choice(Command command) {
    const std::vector<AbilityType>& ability_types = ability_factory_.get_all_types();
    const int choice_index = get_choice_index(command);

    if ((choice_index < 0)
        || (choice_index >= static_cast<int>(ability_types.size()))) {
        return;
    }

    get_player().add_ability(ability_factory_.create(ability_types[choice_index]));
    begin_player_turn();
}

void Level::handle_player_turn_command(Command command) {
	Direction direction;

	if (get_direction_from_command(command, direction)) {
		move_player(direction);
		return;
	}

	if (command == Command::kUseAbility) {
		start_ability_selection();
	}
}

void Level::handle_ability_choice(Command command) {
	if (command == Command::kCancel) {
		state_ = GameState::kPlayerTurn;
		return;
	}

	const int choice_index = get_choice_index(command);

	if (choice_index < 0) {
		return;
	}

	Robot& player = get_player();

	if (choice_index >= player.get_abilities_count()) {
		report_game_error("Invalid ability choice!");
		return;
	}

	selected_ability_index_ = choice_index;
	const Ability* ability = player.get_ability(choice_index);

	if (ability->get_target_type() == AbilityTargetType::kNone) {
		use_selected_ability(player.get_position(), nullptr);
		return;
	}

	state_ = GameState::kChoosingTargetDirection;
}

void Level::handle_target_direction(Command command) {
	if (command == Command::kCancel) {
		state_ = GameState::kPlayerTurn;
		return;
	}

	if (get_direction_from_command(command, target_direction_)) {
		state_ = GameState::kChoosingTargetDistance;
	}
}

void Level::handle_target_distance(Command command) {
	if (command == Command::kCancel) {
		state_ = GameState::kPlayerTurn;
		return;
	}

	const int choice_index = get_choice_index(command);

	if (choice_index < 0) {
		return;
	}

	const int distance = choice_index + 1;
	Robot& player = get_player();
	const Ability* ability = player.get_ability(selected_ability_index_);

	if (distance > ability->get_range()) {
		report_game_error("Invalid distance!");
		return;
	}

	int direction_x = 0;
	int direction_y = 0;

	get_direction_coordinates(target_direction_, direction_x, direction_y);

	const Position target_position(
		player.get_position().get_coord_x() + direction_x * distance,
		player.get_position().get_coord_y() + direction_y * distance);

	Robot* target_robot = nullptr;

	if (ability->get_target_type() == AbilityTargetType::kRobot) {
		target_robot = find_enemy_at(player, target_position);
	}

	use_selected_ability(target_position, target_robot);
}

void Level::handle_rank_up_reward_choice(Command command) {
    const int choice_index = get_choice_index(command);

    if (choice_index < 0) {
        return;
    }

    if (choice_index >= static_cast<int>(menu_options_.size())) {
        report_game_error("Invalid choice!");
        return;
    }

    if (choice_index < static_cast<int>(reward_ability_types_.size())) {
        std::shared_ptr<Ability> new_ability = ability_factory_.create(
            reward_ability_types_[choice_index]);

        get_player().add_ability(new_ability);

        report_game_info(std::string("New ability received: ") + new_ability->get_name());
        finish_reward_selection();
        return;
    }

    start_upgrade_selection();
}

void Level::handle_upgrade_choice(Command command) {
	const int choice_index = get_choice_index(command);

	if (choice_index < 0) {
		return;
	}

	if (choice_index >= static_cast<int>(upgradeable_ability_indexes_.size())) {
		report_game_error("Invalid choice!");
		return;
	}

	Ability* ability = get_player().get_ability(
		upgradeable_ability_indexes_[choice_index]);

	ability->upgrade();

	add_message(std::string(ability->get_name()) + " upgraded successfully!");
	finish_reward_selection();
}

void Level::start_initial_ability_selection() {
    menu_options_.clear();

    for (AbilityType ability_type : ability_factory_.get_all_types()) {
        menu_options_.push_back(ability_factory_.create(ability_type)->get_name());
    }

    state_ = GameState::kChoosingInitialAbility;
}

void Level::start_ability_selection() {
	const Robot& player = get_player();

	menu_options_.clear();

	for (int i = 0; i < player.get_abilities_count(); ++i) {
		menu_options_.push_back(player.get_ability(i)->get_name());
	}

	state_ = GameState::kChoosingAbility;
}

void Level::start_rank_up_reward_selection() {
    reward_ability_types_.clear();
    menu_options_.clear();

    for (AbilityType ability_type : ability_factory_.get_all_types()) {
        if (!player_has_ability(ability_type)) {
            reward_ability_types_.push_back(ability_type);
            menu_options_.push_back(std::string("Get ")
                + ability_factory_.create(ability_type)->get_name());
        }
    }

    if (has_upgradeable_ability()) {
        menu_options_.push_back("Upgrade an existing ability");
    }

    if (menu_options_.empty()) {
        add_message("No available rewards.");
        finish_reward_selection();
        return;
    }

    state_ = GameState::kChoosingRankUpReward;
}

void Level::start_upgrade_selection() {
	const Robot& player = get_player();

	upgradeable_ability_indexes_.clear();
	menu_options_.clear();

	for (int i = 0; i < player.get_abilities_count(); ++i) {
		const Ability* ability = player.get_ability(i);

		if (ability->can_upgrade()) {
			upgradeable_ability_indexes_.push_back(i);
			menu_options_.push_back(std::string(ability->get_name())
				+ " (upgrades: " + std::to_string(ability->get_upgrade_count()) + ")");
		}
	}

	state_ = GameState::kChoosingAbilityToUpgrade;
}

void Level::begin_player_turn() {
	Robot& player = get_player();

	player.apply_status_effects_at_beginning();

	if (player.get_cur_health() <= 0) {
		finish_level(GameState::kPlayerLost);
		return;
	}

	state_ = GameState::kPlayerTurn;
}

void Level::finish_player_action() {
	Robot& player = get_player();
	const int rank_up_count = player.consume_counts_rank_up();

	if (rank_up_count > 0) {
		report_game_info("Your robot reached rank " + std::to_string(player.get_rank()) + "!");

		pending_rank_ups_ += rank_up_count;
		start_rank_up_reward_selection();
		return;
	}

	end_player_turn();
}

void Level::finish_reward_selection() {
	--pending_rank_ups_;

	if (pending_rank_ups_ > 0) {
		start_rank_up_reward_selection();
		return;
	}

	end_player_turn();
}

void Level::end_player_turn() {
	get_player().process_statuses_at_end();

	if (update_finished_state()) {
		return;
	}

	enemies_turn();
	restore_robots_energy();

	if (update_finished_state()) {
		return;
	}

	begin_player_turn();
}

bool Level::update_finished_state() {
    if (!alive_enemies_verification()) {
        finish_level(GameState::kPlayerWon);
        return true;
    }

    if (!alive_player_verification()) {
        finish_level(GameState::kPlayerLost);
        return true;
    }

    return false;
}

void Level::move_player(Direction direction) {
	if (get_player().is_movement_blocked()) {
		report_game_error("Your robot cannot move this turn!");
	}
	else {
		int direction_x = 0;
		int direction_y = 0;

		get_direction_coordinates(direction, direction_x, direction_y);
		move_robot(kFirstPlayerIndex, direction_x, direction_y);
	}

	finish_player_action();
}

void Level::use_selected_ability(const Position& target_position,
	Robot* target_robot) {
	Robot& player = get_player();
	Ability* ability = player.get_ability(selected_ability_index_);

	state_ = GameState::kPlayerTurn;

    if (use_robot_ability(player, *ability, target_position, target_robot)
        != AbilityUseResult::kUsed) {
        add_message("Cannot use this ability!");
        return;
    }

	add_message("Ability used successfully!");
	finish_player_action();
}


Robot Level::create_player_copy() const {
    return get_player();
}

void Level::initialize_random_robots(const LevelParameters& parameters,
    const Robot* carried_player) {
    add_player(carried_player, generate_robot_position());

    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_int_distribution<int> enemy_count_distribution(
        parameters.get_min_enemy_count(), parameters.get_max_enemy_count());
    std::uniform_int_distribution<int> ability_distribution(0, kEnemyAbilityTypesCount - 1);

    const int enemy_count = enemy_count_distribution(generator);

    for (int i = 0; i < enemy_count; ++i) {
        create_enemy(parameters.get_enemy_stat_percent(),
            parameters.get_enemy_rank(),
            generate_robot_position(),
            static_cast<EnemyAbilityType>(ability_distribution(generator)));
    }
}

void Level::initialize_layout_robots(const LevelLayout& layout,
    const Robot* carried_player) {
    add_player(carried_player, layout.get_player_position());

    for (const LevelLayout::EnemySpec& enemy : layout.get_enemies()) {
        create_enemy(kOneHundredPercent, enemy.rank, enemy.position,
            enemy.ability_type);
    }
}

void Level::start(const Robot* carried_player) {
    if (carried_player == nullptr) {
        start_initial_ability_selection();
    }
    else {
        begin_player_turn();
    }
}

void Level::add_player(const Robot* carried_player, const Position& position) {
    if (carried_player == nullptr) {
        create_robot(kPlayerMaxHealth,
            kPlayerMaxEnergy,
            kPlayerAttackIndicator,
            kPlayerRankUpExperience,
            false,
            kPlayerHealAmount,
            kPlayerSpeed,
            position);
        return;
    }

    Robot player = *carried_player;

    player.set_position(position);
    player.restore_energy(player.get_max_energy());
    player.clear_statuses();

    add_robot(std::move(player));
}

void Level::create_enemy(int stat_percent, int rank, const Position& position,
    EnemyAbilityType ability_type) {
    create_robot(kEnemyMaxHealth * stat_percent / kOneHundredPercent,
        kEnemyMaxEnergy,
        kEnemyAttackIndicator * stat_percent / kOneHundredPercent,
        kEnemyRankUpExperience,
        true,
        kEnemyHealAmount,
        kEnemySpeed,
        position);

    robots_.back().promote_to_rank(rank);
    robots_.back().add_ability(create_enemy_ability(ability_type));
}

std::shared_ptr<Ability> Level::create_enemy_ability(
    EnemyAbilityType ability_type) {
    switch (ability_type) {
        case EnemyAbilityType::kHealing:
            return ability_factory_.create(AbilityType::kHealing);

        case EnemyAbilityType::kTeleportation:
            return ability_factory_.create(AbilityType::kTeleportation);
    }

    throw std::invalid_argument("Unknown enemy ability type");
}


void Level::validate_restored_state() const {
    if (robots_.size() < 2) {
        throw std::invalid_argument("Level must contain the player and at least one enemy");
    }

    const Robot& player = get_player();

    if (player.get_enemy()) {
        throw std::invalid_argument("The first robot must be the player");
    }

    if (player.get_cur_health() <= 0) {
        throw std::invalid_argument("The player must be alive");
    }

    if (player.get_abilities_count() == 0) {
        throw std::invalid_argument("The player must have an ability");
    }

    bool has_living_enemy = false;

    for (std::size_t i = kFirstEnemyIndex; i < robots_.size(); ++i) {
        if (!robots_[i].get_enemy()) {
            throw std::invalid_argument("Only the first robot can be the player");
        }

        if (robots_[i].get_cur_health() > 0) {
            has_living_enemy = true;
        }
    }

    if (!has_living_enemy) {
        throw std::invalid_argument("Level must contain a living enemy");
    }

    for (std::size_t i = 0; i < robots_.size(); ++i) {
        validate_robot_position(i);
    }
}

void Level::validate_robot_position(std::size_t robot_index) const {
    const Robot& robot = robots_[robot_index];
    const int column = robot.get_position().get_coord_x();
    const int row = robot.get_position().get_coord_y();

    if ((column < 0) || (column >= game_field_.get_width())
        || (row < 0) || (row >= game_field_.get_height())) {
        throw std::invalid_argument("Robot is outside the field");
    }

    if (robot.get_cur_health() <= 0) {
        return;
    }

    if (!game_field_.get_square(row, column).get_walkable()) {
        throw std::invalid_argument("A living robot stands on an unwalkable square");
    }

    for (std::size_t i = 0; i < robot_index; ++i) {
        if ((robots_[i].get_cur_health() > 0)
            && (robots_[i].get_position() == robot.get_position())) {
            throw std::invalid_argument("Two living robots stand on one square");
        }
    }
}

void Level::set_logger(std::shared_ptr<Logger> logger) {
    if (logger == nullptr) {
        throw std::invalid_argument("Logger must not be null");
    }

    logger_ = std::move(logger);
}

void Level::log(LogLevel log_level, const std::string& message) const {
    logger_->log(log_level, message);
}

void Level::report_game_info(const std::string& message) {
    add_message(message);
    log(LogLevel::kGameInfo, message);
}

void Level::report_game_error(const std::string& message) {
    add_message(message);
    log(LogLevel::kGameError, message);
}

void Level::finish_level(GameState finished_state) {
    state_ = finished_state;

    if (finished_state == GameState::kPlayerWon) {
        log(LogLevel::kGameInfo, "Player won the level");
    }
    else {
        log(LogLevel::kGameInfo, "Player lost the game");
    }
}

void Level::log_movement(int robot_index, int direction_x, int direction_y,
    const Position& start_position, MovementResult result) const {
    const Robot& robot = robots_[robot_index];
    const std::string name = get_robot_name(robot);
    const std::string direction_text = get_direction_text(direction_x, direction_y);
    const bool has_moved = !(robot.get_position() == start_position);

    if (has_moved) {
        log(LogLevel::kGameInfo, name + " moved " + direction_text + " from "
            + get_position_text(start_position) + " to "
            + get_position_text(robot.get_position()));
    }

    switch (result) {
        case MovementResult::kStoppedByRobot:
            log(LogLevel::kGameInfo, name + " interacted with a robot while moving "
                + direction_text + " (attack or heal)");
            break;

        case MovementResult::kStoppedByBorder:
            if (!has_moved) {
                log(LogLevel::kGameError, name + " tried to leave the field moving "
                    + direction_text + " from " + get_position_text(start_position));
            }
            break;

        case MovementResult::kStoppedByWall:
            if (!has_moved) {
                log(LogLevel::kGameError, name
                    + " tried to step on an unwalkable square moving "
                    + direction_text + " from " + get_position_text(start_position));
            }
            break;

        case MovementResult::kNotEnoughSpeed:
        case MovementResult::kCompleted:
            if (!has_moved) {
                log(LogLevel::kGameInfo, name + " could not move " + direction_text
                    + ": not enough speed");
            }
            break;
    }
}

void Level::log_ability_use(const Robot& robot, const Ability& ability,
    const Position& target_position, const Robot* target_robot,
    AbilityUseResult result) const {
    std::string description = get_robot_name(robot)
        + (result == AbilityUseResult::kUsed ? " used " : " failed to use ")
        + ability.get_name();

    switch (ability.get_target_type()) {
        case AbilityTargetType::kPosition:
            description += " targeting " + get_position_text(target_position);
            break;

        case AbilityTargetType::kRobot:
            if (target_robot != nullptr) {
                description += " targeting " + get_robot_name(*target_robot);
            }
            else {
                description += " without a target";
            }
            break;

        case AbilityTargetType::kNone:
            break;
    }

    if (result == AbilityUseResult::kUsed) {
        log(LogLevel::kGameInfo, description);
        return;
    }

    log(LogLevel::kGameError, description + ": " + get_failure_reason(result));
}