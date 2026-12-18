#ifndef KEY_BINDINGS_H
#define KEY_BINDINGS_H

#include "Command.h"

#include <map>
#include <optional>
#include <string>
#include <vector>

class KeyBindings {
public:
	KeyBindings();

	bool load_from_file(const std::string& file_path, std::string& error_message);

	std::optional<Command> find_command(char key) const;
	std::optional<char> find_key(Command command) const;

private:
	struct CommandInfo {
		Command command;
		std::string name;
		char default_key;
	};

	const CommandInfo* find_info_by_name(const std::string& name) const;
	std::string trim(const std::string& text) const;

	std::vector<CommandInfo> commands_info_;
	std::map<char, Command> command_by_key_;
};

#endif