#ifndef COMMAND_READER_H
#define COMMAND_READER_H

#include "Command.h"
#include "KeyBindings.h"

#include <optional>

class CommandReader {
public:
	explicit CommandReader(KeyBindings key_bindings);

	std::optional<Command> read_command() const;

private:
	KeyBindings key_bindings_;
};

#endif