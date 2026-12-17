#ifndef GAME_VISUAL_H
#define GAME_VISUAL_H

#include "Game_field.h"
#include "Robot.h"
#include "Status.h"
#include "Level.h"
#include "Command.h"
#include "KeyBindings.h"
#include <vector>
#include <cstddef>
#include <string>


enum class VisualizationMode {
    kStandard,
    kEnemies,
    kUnwalkable,
    kStatuses
};

class Game_visual {
    const char* get_robot_color(std::size_t robot_index) const;
    const char* get_status_color(StatusType status_type) const;
    char get_status_symbol(StatusType status_type) const;

    void show_square(const Square& square, int row, int column,
        const std::vector<Robot>& robots) const;

    std::string get_square_display(const Square& square) const;
    void show_status_legend() const;
    std::vector<std::vector<std::string>> create_robot_cards(
        const std::vector<Robot>& robots) const;
    std::size_t get_robot_card_width(const std::vector<std::vector<std::string>>& robot_cards,
        std::size_t first_card, std::size_t last_card) const;

    VisualizationMode current_mode_ = VisualizationMode::kStandard;
    void show_enemies_mode(const Game_field& game_field,
        const std::vector<Robot>& robots) const;
    void show_unwalkable_mode(const Game_field& game_field,
        const std::vector<Robot>& robots) const;
    void show_statuses_mode(const Game_field& game_field,
        const std::vector<Robot>& robots) const;
    bool show_robot_at_position(int row, int column,
        const std::vector<Robot>& robots, bool highlight_enemies) const;
    static constexpr int kModesCount = 4;
	void show_prompt(const Level& game) const;
	void show_menu(const std::vector<std::string>& menu_options) const;
	std::string get_key_text(Command command) const;
	KeyBindings key_bindings_;
    
public:
    void show(const Game_field& game_field, const std::vector<Robot>& robots) const;
    void set_view_mode(VisualizationMode mode);
    explicit Game_visual(KeyBindings key_bindings);
    void show_game(const Level& level, int level_number, const std::string& notice) const;
	void switch_to_next_mode();
    void show_main_menu(const std::string& mode_name, const std::string& notice) const;
};

#endif