#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H

#include "Level.h"
#include "LevelLayout.h"

#include <string>
#include <vector>


class FixedLevelGenerator {
public:
	explicit FixedLevelGenerator(const std::string& file_path);

	Level create_level(int level_number, const Robot* carried_player) const;

	std::string get_mode_name() const;
	bool has_next_level(int level_number) const;

private:
	void validate_layouts() const;

	std::vector<LevelLayout> layouts_;
};

#endif