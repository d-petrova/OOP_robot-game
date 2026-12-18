#ifndef LEVEL_H
#define LEVEL_H

#include "Game_field.h"
#include "Robot.h"
#include "Position.h"
#include "Movement.h"
#include "Command.h"
#include "GameState.h"
#include "LevelParameters.h"
#include "EnemyAbilityType.h"
#include "LevelLayout.h"
#include "AbilityFactory.h"
#include "AbilityType.h"
#include "AbilityUseResult.h"
#include "Logger.h"
#include "LogLevel.h"
#include "MovementResult.h"
#include "NullLogger.h"
#include <vector>
#include <string>
#include <memory>


class Level {
    enum class Direction {
        kUp,
        kDown,
        kLeft,
        kRight
    };

    Game_field game_field_;
    std::vector<Robot> robots_;
    AbilityFactory ability_factory_;
    void create_robot(int max_health, int max_energy, int attack_indicator,
        int rank_up_experience, bool enemy, int heal_amount, int speed,
        const Position& position);
    void initialize_random_robots(const LevelParameters& parameters,
        const Robot* carried_player);
    void initialize_layout_robots(const LevelLayout& layout,
        const Robot* carried_player);
    void start(const Robot* carried_player);
    void add_player(const Robot* carried_player, const Position& position);
    void create_enemy(int stat_percent, int rank, const Position& position,
        EnemyAbilityType ability_type);
    std::shared_ptr<Ability> create_enemy_ability(EnemyAbilityType ability_type);
    bool alive_enemies_verification() const;
    bool alive_player_verification() const;

    Position generate_robot_position();
    bool is_position_available(const Position& position) const;
    Robot* find_enemy_at(const Robot& attacker, const Position& position);

    void enemies_turn();
    void get_direction_coordinates(Direction direction,
        int& direction_x, int& direction_y) const;
    AbilityUseResult use_robot_ability(Robot& robot, Ability& ability,
        const Position& target_position, Robot* target_robot = nullptr);

    void restore_robots_energy();

    static constexpr int kOneHundredPercent = 100;
    
    static const int kPlayerMaxHealth = 100;
    static const int kPlayerMaxEnergy = 100;
    static const int kPlayerAttackIndicator = 35;
    static const int kPlayerRankUpExperience = 100;
    static const int kPlayerHealAmount = 10;
    static const int kPlayerSpeed = 4;

    static const int kEnemyMaxHealth = 100;
    static const int kEnemyMaxEnergy = 100;
    static const int kEnemyAttackIndicator = 15;
    static const int kEnemyRankUpExperience = 100;
    static const int kEnemyHealAmount = 10;
    static const int kEnemySpeed = 4;

    static const int kMaxEnemyCount = 6;

    static constexpr int kEnergyRestoreAmount = 5;


    static const int kFirstPlayerIndex = 0;
    static const int kFirstEnemyIndex = 1;

    static constexpr int kEnemyAbilityTypesCount = 2;

    static constexpr int kMaxTeleportRadius = 5;

    bool player_has_ability(AbilityType ability_type) const;
    
    std::vector<std::string> messages_;

	void add_message(const std::string& message);
	void redraw() const;


    Robot& get_player();
	const Robot& get_player() const;
	int get_choice_index(Command command) const;
	bool get_direction_from_command(Command command, Direction& direction) const;
    std::string get_robot_name(const Robot& robot) const;
    std::string get_position_text(const Position& position) const;
    std::string get_direction_text(int direction_x, int direction_y) const;
    std::string get_failure_reason(AbilityUseResult result) const;
	bool has_upgradeable_ability() const;

	void handle_initial_ability_choice(Command command);
	void handle_player_turn_command(Command command);
	void handle_ability_choice(Command command);
	void handle_target_direction(Command command);
	void handle_target_distance(Command command);
	void handle_rank_up_reward_choice(Command command);
	void handle_upgrade_choice(Command command);

	void start_initial_ability_selection();
	void start_ability_selection();
	void start_rank_up_reward_selection();
	void start_upgrade_selection();
	void begin_player_turn();
	void finish_player_action();
	void finish_reward_selection();
	void end_player_turn();
	bool update_finished_state();
	void move_player(Direction direction);
	void use_selected_ability(const Position& target_position, Robot* target_robot);

    void validate_restored_state() const;
    void validate_robot_position(std::size_t robot_index) const;

    void log(LogLevel log_level, const std::string& message) const;
    void report_game_info(const std::string& message);
    void report_game_error(const std::string& message);
    void finish_level(GameState finished_state);
    void log_movement(int robot_index, int direction_x, int direction_y,
        const Position& start_position, MovementResult result) const;
    void log_ability_use(const Robot& robot, const Ability& ability,
        const Position& target_position, const Robot* target_robot,
        AbilityUseResult result) const;

	GameState state_ = GameState::kChoosingInitialAbility;
    std::shared_ptr<Logger> logger_ = std::make_shared<NullLogger>();
	std::vector<std::string> menu_options_;
	Direction target_direction_ = Direction::kUp;
	int selected_ability_index_ = 0;
	int pending_rank_ups_ = 0;
	std::vector<AbilityType> reward_ability_types_;

	std::vector<int> upgradeable_ability_indexes_;

public:
    Level(const LevelParameters& parameters, const Robot* carried_player = nullptr);
    Level(const LevelLayout& layout, const Robot* carried_player = nullptr);
    Level(Game_field game_field, std::vector<Robot> robots);
    Robot create_player_copy() const;

    void add_robot(Robot robot);
    void move_robot(int robot_index, int direction_x, int direction_y);
    
    void process_command(Command command);

    void set_logger(std::shared_ptr<Logger> logger);

    GameState get_state() const;
    bool is_finished() const;
    const Game_field& get_game_field() const;
    const std::vector<Robot>& get_robots() const;
    const std::vector<std::string>& get_menu_options() const;
    const std::vector<std::string>& get_messages() const;
    int get_selected_ability_range() const;
};

#endif