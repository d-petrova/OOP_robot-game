#include "KeyBindings.h"

#include <fstream>
#include <utility>

KeyBindings::KeyBindings()
	: commands_info_{
		{Command::kMoveUp, "move_up", 'w'},
		{Command::kMoveDown, "move_down", 's'},
		{Command::kMoveLeft, "move_left", 'a'},
		{Command::kMoveRight, "move_right", 'd'},
		{Command::kUseAbility, "use_ability", 'e'},
		{Command::kSwitchViewMode, "switch_view_mode", 'v'},
		{Command::kSaveGame, "save_game", 'p'},
		{Command::kLoadGame, "load_game", 'l'},
		{Command::kExitToMenu, "exit_to_menu", 'm'},
		{Command::kChoice1, "choice_1", '1'},
		{Command::kChoice2, "choice_2", '2'},
		{Command::kChoice3, "choice_3", '3'},
		{Command::kChoice4, "choice_4", '4'},
		{Command::kChoice5, "choice_5", '5'},
		{Command::kCancel, "cancel", 'x'}} {
	for (const CommandInfo& info : commands_info_) {
		command_by_key_[info.default_key] = info.command;
	}
}

bool KeyBindings::load_from_file(const std::string& file_path,
	std::string& error_message) {
	std::ifstream file(file_path);

	if (!file) {
		error_message = "Cannot open controls file: " + file_path;
		return false;
	}

	std::map<Command, char> key_by_command;
	std::string line;

	while (std::getline(file, line)) {
		line = trim(line);

		if (line.empty() || (line[0] == '#')) {
			continue;
		}

		const std::size_t separator_position = line.find('=');

		if (separator_position == std::string::npos) {
			error_message = "Invalid line (expected name=key): " + line;
			return false;
		}

		const std::string name = trim(line.substr(0, separator_position));
		const std::string key_text = trim(line.substr(separator_position + 1));

		const CommandInfo* info = find_info_by_name(name);

		if (info == nullptr) {
			error_message = "Unknown command: " + name;
			return false;
		}

		if (key_text.size() != 1) {
			error_message = "Key must be one character for command: " + name;
			return false;
		}

		if (key_by_command.count(info->command) > 0) {
			error_message = "Several keys assigned to command: " + name;
			return false;
		}

		key_by_command[info->command] = key_text[0];
	}

	std::map<char, Command> new_command_by_key;

	for (const CommandInfo& info : commands_info_) {
		const auto found = key_by_command.find(info.command);

		if (found == key_by_command.end()) {
			error_message = "No key assigned to command: " + info.name;
			return false;
		}

		if (!new_command_by_key.emplace(found->second, info.command).second) {
			error_message = std::string("One key assigned to several commands: ")
				+ found->second;
			return false;
		}
	}

	command_by_key_ = std::move(new_command_by_key);
	return true;
}

std::optional<Command> KeyBindings::find_command(char key) const {
	const auto found = command_by_key_.find(key);

	if (found == command_by_key_.end()) {
		return std::nullopt;
	}

	return found->second;
}

std::optional<char> KeyBindings::find_key(Command command) const {
	for (const auto& key_and_command : command_by_key_) {
		if (key_and_command.second == command) {
			return key_and_command.first;
		}
	}

	return std::nullopt;
}

const KeyBindings::CommandInfo* KeyBindings::find_info_by_name(
	const std::string& name) const {
	for (const CommandInfo& info : commands_info_) {
		if (info.name == name) {
			return &info;
		}
	}

	return nullptr;
}

std::string KeyBindings::trim(const std::string& text) const {
	const std::string whitespace = " \t\r\n";
	const std::size_t first = text.find_first_not_of(whitespace);

	if (first == std::string::npos) {
		return "";
	}

	const std::size_t last = text.find_last_not_of(whitespace);

	return text.substr(first, last - first + 1);
}