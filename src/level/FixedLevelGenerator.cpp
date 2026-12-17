#include "FixedLevelGenerator.h"

#include "Game_field.h"
#include "LevelLayoutReader.h"
#include "GameModeNames.h"

#include <stdexcept>


FixedLevelGenerator::FixedLevelGenerator(const std::string& file_path)
	: layouts_(LevelLayoutReader().read_from_file(file_path)) {
	validate_layouts();
}

Level FixedLevelGenerator::create_level(int level_number,
	const Robot* carried_player) const {
	if ((level_number < 1) || (level_number > static_cast<int>(layouts_.size()))) {
		throw std::out_of_range("Level number is out of range");
	}

	return Level(layouts_[level_number - 1], carried_player);
}

std::string FixedLevelGenerator::get_mode_name() const {
    return GameModeNames::kFixed;
}


bool FixedLevelGenerator::has_next_level(int level_number) const {
	return level_number < static_cast<int>(layouts_.size());
}

void FixedLevelGenerator::validate_layouts() const {
	for (std::size_t i = 0; i < layouts_.size(); ++i) {
		try {
			[[maybe_unused]] const Game_field probe_field(layouts_[i]);
		}
		catch (const std::invalid_argument& error) {
			throw std::runtime_error("Level " + std::to_string(i + 1) + ": "
				+ error.what());
		}
	}
}
