#include "Game_visual.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <optional>
#include <utility>


const char* Game_visual::get_robot_color(std::size_t robot_index) const {
    const char* kGreen = "\033[32m";

    const char* kEnemyColors[] = {
        "\033[31m",       // Красный
        "\033[38;5;130m", // Коричневый
        "\033[38;5;88m",  // Бордовый
        "\033[38;5;208m", // Оранжевый
        "\033[35m",       // Фиолетовый
        "\033[36m"        // Голубой
    };

    if (robot_index == 0) {
        return kGreen;
    }

    const std::size_t enemy_index = robot_index - 1;
    const std::size_t colors_count = sizeof(kEnemyColors) / sizeof(kEnemyColors[0]);

    return kEnemyColors[enemy_index % colors_count];
}

const char* Game_visual::get_status_color(StatusType status_type) const {
    switch (status_type) {
        case StatusType::kBurning:
            return "\033[41m";      // Красный фон
        case StatusType::kShield:
            return "\033[46m";      // Голубой фон
        case StatusType::kOverload:
            return "\033[48;5;255m";  // Светло-серый фон
        case StatusType::kSlowdown:
            return "\033[43m";      // Жёлтый фон
        default:
            return "\033[0m";
    }
}

char Game_visual::get_status_symbol(StatusType status_type) const {
    switch (status_type) {
        case StatusType::kBurning:
            return 'B';
        case StatusType::kShield:
            return 'H';
        case StatusType::kOverload:
            return 'O';
        case StatusType::kSlowdown:
            return 'S';
        default:
            return '?';
    }
}


std::string Game_visual::get_square_display(
    const Square& square
) const {
    const char* kReset = "\033[0m";

    if (!square.get_walkable()) {
        return "# ";
    }

    std::vector<StatusType> status_types =
        square.get_status_types();

    const char* movement_color = "\033[90m";

    if (square.get_movement_cost() == 2) {
        movement_color = "\033[35m";
    } else if (square.get_movement_cost() == 3) {
        movement_color = "\033[38;5;32m";
    }

    std::string result;

    if (status_types.empty()) {
        result += movement_color;
        result += "▪ ";
        result += kReset;

        return result;
    }

    if (status_types.size() == 1) {
        result += movement_color;
        result += get_status_color(status_types[0]);
        result += "▪ ";
        result += kReset;

        return result;
    }

    for (std::size_t i = 0; i < 2; ++i) {
        result += movement_color;
        result += get_status_color(status_types[i]);
        result += "▪";
        result += kReset;
    }

    return result;
}


void Game_visual::show(const Game_field& game_field,
    const std::vector<Robot>& robots) const {
    std::cout << "\033[H\033[J";

    if (current_mode_ == VisualizationMode::kEnemies) {
        show_enemies_mode(game_field, robots);
        return;
    }

    if (current_mode_ == VisualizationMode::kUnwalkable) {
        show_unwalkable_mode(game_field, robots);
        return;
    }

    if (current_mode_ == VisualizationMode::kStatuses) {
        show_statuses_mode(game_field, robots);
        return;
    }

    const char* kReset = "\033[0m";

    std::vector<std::vector<std::string>> robot_cards =
        create_robot_cards(robots);

    const int panel_offset = 4;
    const int card_gap = 3;

    std::size_t player_card_width = 0;

    if (!robot_cards.empty()) {
        player_card_width = get_robot_card_width(
            robot_cards, 0, 1);
    }

    std::size_t enemy_card_width = 0;

    if (robot_cards.size() > 1) {
        enemy_card_width = get_robot_card_width(
            robot_cards, 1, robot_cards.size());
    }

    std::size_t enemy_count = 0;

    if (!robot_cards.empty()) {
        enemy_count = robot_cards.size() - 1;
    }

    const std::size_t enemy_rows = (enemy_count + 1) / 2;

    std::size_t player_height = 0;

    if (!robot_cards.empty()) {
        player_height = robot_cards[0].size();
    }

    std::size_t enemy_card_height = 0;

    for (std::size_t i = 1; i < robot_cards.size(); ++i) {
        enemy_card_height = std::max(enemy_card_height, robot_cards[i].size());
    }

    const std::size_t enemy_block_height = enemy_card_height + 1;

    std::size_t enemy_panel_height = 0;

    if (enemy_rows > 0) {
        enemy_panel_height = enemy_rows * enemy_block_height - 1;
    }

    const std::size_t panel_height = std::max(
        player_height,
        enemy_panel_height);

    const std::size_t total_rows = std::max(
        static_cast<std::size_t>(game_field.get_height()),
        panel_height);

    for (std::size_t row = 0; row < total_rows; ++row) {

        if (row < static_cast<std::size_t>(game_field.get_height())) {

            for (int column = 0;
                column < game_field.get_width(); ++column) {

                const Square& square = game_field.get_square(
                    static_cast<int>(row), column
                );

                show_square(
                    square,
                    static_cast<int>(row),
                    column,
                    robots
                );
            }
        } else {
            std::cout << std::string(game_field.get_width() * 2, ' ');
        }

        std::cout << std::string(panel_offset, ' ');

        if (row < player_height) {
            const std::string& line = robot_cards[0][row];

            if (row == 0) {
                std::cout << get_robot_color(0) << line << kReset;
            } else {
                std::cout << line;
            }

            std::cout << std::string(player_card_width - line.size(), ' ');
        } else {
            std::cout << std::string(player_card_width, ' ');
        }

        std::cout << std::string(card_gap, ' ');

        const std::size_t enemy_row = row / enemy_block_height;
        const std::size_t card_line = row % enemy_block_height;

        if (enemy_row < enemy_rows) {
            const std::size_t first_enemy = 1 + enemy_row * 2;
            const std::size_t second_enemy = first_enemy + 1;

            if (card_line < robot_cards[first_enemy].size()) {
                const std::string& line =
                    robot_cards[first_enemy][card_line];

                if (card_line == 0) {
                    std::cout << get_robot_color(first_enemy)
                              << line << kReset;
                } else {
                    std::cout << line;
                }

                std::cout << std::string(
                    enemy_card_width - line.size(), ' ');
            } else {
                std::cout << std::string(enemy_card_width, ' ');
            }

            std::cout << std::string(card_gap, ' ');

            if (second_enemy < robot_cards.size() &&
                card_line < robot_cards[second_enemy].size()) {

                const std::string& line =
                    robot_cards[second_enemy][card_line];

                if (card_line == 0) {
                    std::cout << get_robot_color(second_enemy)
                              << line << kReset;
                } else {
                    std::cout << line;
                }
            }
        }

        std::cout << '\n';
    }

    std::cout << '\n';
    show_status_legend();
}



void Game_visual::show_square(const Square& square,
    int row, int column, const std::vector<Robot>& robots) const {
    if (show_robot_at_position(row, column, robots, false)) {
        return;
    }

    std::cout << get_square_display(square);
}


void Game_visual::show_status_legend() const {
    const char* kReset = "\033[0m";

    std::cout << "STATUS LEGEND\n";

    std::cout << get_status_color(StatusType::kBurning)
              << " B " << kReset << " Burning\n";

    std::cout << get_status_color(StatusType::kShield)
              << " H " << kReset << " Shield\n";

    std::cout << get_status_color(StatusType::kOverload)
              << " O " << kReset << " Overload\n";

    std::cout << get_status_color(StatusType::kSlowdown)
              << " S " << kReset << " Slowdown\n";

    std::cout << '\n';
}



std::vector<std::vector<std::string>> Game_visual::create_robot_cards(
    const std::vector<Robot>& robots) const {
    
        std::vector<std::vector<std::string>> robot_cards;

    if (!robots.empty()) {
        const Robot& player = robots[0];

        std::vector<std::string> player_card;

        player_card.push_back("    PLAYER    ");
        player_card.push_back("HP: " + std::to_string(player.get_cur_health()) +
            "/" + std::to_string(player.get_max_health()));
        player_card.push_back("Energy: " + std::to_string(player.get_cur_energy()) +
            "/" + std::to_string(player.get_max_energy()));
        player_card.push_back("Attack: " + std::to_string(player.get_attack_indicator()));
        player_card.push_back("Rank: " + std::to_string(player.get_rank()));
        player_card.push_back("XP: " + std::to_string(player.get_cur_experience()) +
            "/" + std::to_string(player.get_rank_up_experience()));

        player_card.push_back("Abilities:");

        for (int i = 0; i < player.get_abilities_count(); ++i) {
            Ability* ability = player.get_ability(i);

            if (ability != nullptr) {
                player_card.push_back(
                    std::string("- ") + ability->get_name()
                );
            }
        }

        robot_cards.push_back(player_card);
    }

    for (std::size_t i = 1; i < robots.size(); ++i) {
        const Robot& enemy = robots[i];

        std::vector<std::string> enemy_card;

        enemy_card.push_back("=== ENEMY " + std::to_string(i) + " ===");

        enemy_card.push_back("HP: " + std::to_string(enemy.get_cur_health()) +
            "/" + std::to_string(enemy.get_max_health()));
        enemy_card.push_back("Energy: " + std::to_string(enemy.get_cur_energy()) +
            "/" + std::to_string(enemy.get_max_energy()));
        enemy_card.push_back("Attack: " + std::to_string(enemy.get_attack_indicator()));
        enemy_card.push_back("Rank: " + std::to_string(enemy.get_rank()));

        for (int j = 0; j < enemy.get_abilities_count(); ++j) {
            Ability* ability = enemy.get_ability(j);

            if (ability != nullptr) {
                enemy_card.push_back(std::string("Ability: ") + ability->get_name()
                );
            }
        }

        robot_cards.push_back(enemy_card);
    }

    return robot_cards;
}


std::size_t Game_visual::get_robot_card_width(const std::vector<std::vector<std::string>>& robot_cards,
    std::size_t first_card, std::size_t last_card) const {
    std::size_t max_width = 0;

    for (std::size_t i = first_card; i < last_card; ++i) {
        for (std::size_t j = 0; j < robot_cards[i].size(); ++j) {
            max_width = std::max(max_width, robot_cards[i][j].size());
        }
    }

    return max_width;
}

void Game_visual::set_view_mode(VisualizationMode mode) {
    current_mode_ = mode;
}

void Game_visual::show_unwalkable_mode(const Game_field& game_field,
    const std::vector<Robot>& robots) const {
    
    const char* kReset = "\033[0m";
    const char* kUnwalkableHighlight = "\033[91m";

    std::cout << "UNWALKABLE CELLS HIGHLIGHT MODE\n\n";

    for (int row = 0; row < game_field.get_height(); ++row) {
        for (int column = 0; column < game_field.get_width(); ++column) {
            
            bool robot_found = show_robot_at_position(row, column,
                robots, false);

            if (!robot_found) {
                const Square& square = game_field.get_square(row, column);

                if (!square.get_walkable()) {
                    std::cout << kUnwalkableHighlight << "# " << kReset;
                } else {
                    std::cout << "▪ ";
                }
            }
        }

        std::cout << '\n';
    }

    std::cout << "\nRed symbols # - unwalkable cells\n";
}

void Game_visual::show_enemies_mode(const Game_field& game_field,
    const std::vector<Robot>& robots) const {

    std::cout << "ENEMY HIGHLIGHT MODE\n\n";

    for (int row = 0; row < game_field.get_height(); ++row) {
        for (int column = 0; column < game_field.get_width(); ++column) {
            bool robot_found = show_robot_at_position(row, column,
                robots, true);

            if (!robot_found) {
                const Square& square = game_field.get_square(row, column);

                if (!square.get_walkable()) {
                    std::cout << "# ";
                } else {
                    std::cout << "▪ ";
                }
            }
        }

        std::cout << '\n';
    }

    std::cout << "\nRed circles - enemies\n";
}

void Game_visual::show_statuses_mode(const Game_field& game_field,
    const std::vector<Robot>& robots) const {
    
    const char* kReset = "\033[0m";
    const char* kStatusHighlight = "\033[93m";

    std::cout << "STATUS CELLS HIGHLIGHT MODE\n\n";

    for (int row = 0; row < game_field.get_height(); ++row) {
        for (int column = 0; column < game_field.get_width(); ++column) {
            
            bool robot_found = show_robot_at_position(row, column,
                robots, false);

            if (!robot_found) {
                const Square& square = game_field.get_square(row, column);

                if (!square.get_walkable()) {
                    std::cout << "# ";
                } else {
                    std::vector<StatusType> status_types =
                        square.get_status_types();

                    if (!status_types.empty()) {
                        std::cout << kStatusHighlight << "▪ "
                                  << kReset;
                    } else {
                        std::cout << get_square_display(square);
                    }
                }
            }
        }

        std::cout << '\n';
    }

    std::cout << "\nYellow symbols - cells with statuses\n";
}

bool Game_visual::show_robot_at_position(int row, int column,
    const std::vector<Robot>& robots, bool highlight_enemies) const {
    
    const char* kReset = "\033[0m";
    const char* kEnemyHighlight = "\033[91m";

    for (std::size_t i = 0; i < robots.size(); ++i) {
        const Robot& robot = robots[i];

        int robot_x = robot.get_position().get_coord_x();
        int robot_y = robot.get_position().get_coord_y();

        if (robot_x == column &&
            robot_y == row &&
            robot.get_cur_health() > 0) {

            if (robot.get_enemy() && highlight_enemies) {
                std::cout << kEnemyHighlight << "● " << kReset;
            } else if (robot.get_enemy()) {
                std::cout << get_robot_color(i) << "● " << kReset;
            }else {
                std::cout << get_robot_color(i) << "P " << kReset;
            }

            return true;
        }
    }

    return false;
}

Game_visual::Game_visual(KeyBindings key_bindings)
	: key_bindings_(std::move(key_bindings)) {
}

void Game_visual::show_game(const Level& level, int level_number,
	const std::string& notice) const {
	show(level.get_game_field(), level.get_robots());

	std::cout << "Level: " << level_number << '\n';

	if (!notice.empty()) {
		std::cout << notice << '\n';
	}

	for (const std::string& message : level.get_messages()) {
		std::cout << message << '\n';
	}

	show_prompt(level);
}

void Game_visual::switch_to_next_mode() {
	const int next_mode = (static_cast<int>(current_mode_) + 1) % kModesCount;

	current_mode_ = static_cast<VisualizationMode>(next_mode);
}

std::string Game_visual::get_key_text(Command command) const {
	const std::optional<char> key = key_bindings_.find_key(command);

	if (!key.has_value()) {
		return "?";
	}

	return std::string(1, *key);
}

void Game_visual::show_menu(const std::vector<std::string>& menu_options) const {
	for (std::size_t i = 0; i < menu_options.size(); ++i) {
		// Команды kChoice1..kChoice5 идут в перечислении подряд.
		const Command choice_command = static_cast<Command>(
			static_cast<int>(Command::kChoice1) + static_cast<int>(i));

		std::cout << "[" << get_key_text(choice_command) << "] "
				  << menu_options[i] << '\n';
	}
}

void Game_visual::show_prompt(const Level& game) const {
	const std::string cancel_hint =
		" ([" + get_key_text(Command::kCancel) + "] - cancel)";

	switch (game.get_state()) {
		case GameState::kChoosingInitialAbility:
			std::cout << "Choose your initial ability:\n";
			show_menu(game.get_menu_options());
			break;

		case GameState::kPlayerTurn:
			std::cout << "Your turn: move ["
					  << get_key_text(Command::kMoveUp) << "/"
					  << get_key_text(Command::kMoveLeft) << "/"
					  << get_key_text(Command::kMoveDown) << "/"
					  << get_key_text(Command::kMoveRight) << "], ability ["
					  << get_key_text(Command::kUseAbility) << "], view ["
					  << get_key_text(Command::kSwitchViewMode) << "]\n"
                      << "Game: save [" << get_key_text(Command::kSaveGame)
                      << "], load [" << get_key_text(Command::kLoadGame)
                      << "], menu [" << get_key_text(Command::kExitToMenu) << "]\n";
			break;

		case GameState::kChoosingAbility:
			std::cout << "Choose an ability" << cancel_hint << ":\n";
			show_menu(game.get_menu_options());
			break;

		case GameState::kChoosingTargetDirection:
			std::cout << "Choose target direction ["
					  << get_key_text(Command::kMoveUp) << "/"
					  << get_key_text(Command::kMoveLeft) << "/"
					  << get_key_text(Command::kMoveDown) << "/"
					  << get_key_text(Command::kMoveRight) << "]"
					  << cancel_hint << "\n";
			break;

		case GameState::kChoosingTargetDistance: {
			std::vector<std::string> distance_options;

			for (int distance = 1; distance <= game.get_selected_ability_range();
				++distance) {
				distance_options.push_back("Distance " + std::to_string(distance));
			}

			std::cout << "Choose distance" << cancel_hint << ":\n";
			show_menu(distance_options);
			break;
		}

		case GameState::kChoosingRankUpReward:
			std::cout << "Choose your rank-up reward:\n";
			show_menu(game.get_menu_options());
			break;

		case GameState::kChoosingAbilityToUpgrade:
			std::cout << "Choose an ability to upgrade:\n";
			show_menu(game.get_menu_options());
			break;

		case GameState::kPlayerWon:
			std::cout << "You win!:)\n";
			break;

		case GameState::kPlayerLost:
			std::cout << "You lose:(\n";
			break;
	}
}

void Game_visual::show_main_menu(const std::string& mode_name,
    const std::string& notice) const {
    std::cout << "\033[H\033[J";
    std::cout << "ROBOT GAME (" << mode_name << " mode)\n\n";

    if (!notice.empty()) {
        std::cout << notice << "\n\n";
    }

    show_menu({"New game", "Load game", "Exit"});
}