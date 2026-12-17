#include "CommandReader.h"

#include <iostream>
#include <stdexcept>
#include <utility>


CommandReader::CommandReader(KeyBindings key_bindings)
	: key_bindings_(std::move(key_bindings)) {
}

std::optional<Command> CommandReader::read_command() const {
	char key;

	if (!(std::cin >> key)) {
		throw std::runtime_error("Input stream closed");
	}

	return key_bindings_.find_command(key);
}