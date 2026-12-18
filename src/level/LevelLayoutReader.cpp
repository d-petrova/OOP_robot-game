#include "LevelLayoutReader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

std::vector<LevelLayout> LevelLayoutReader::read_from_file(
    const std::string& file_path) const {
    std::ifstream file(file_path);

    if (!file) {
        throw std::runtime_error("Cannot open levels file: " + file_path);
    }

    std::vector<LevelLayout> layouts;
    std::vector<std::string> words;
    int line_number = 0;

    while (read_next_words(file, line_number, words)) {
        expect_line(words, kLevelKeyword, 1, line_number);
        layouts.push_back(read_level(file, line_number));
    }

    if (layouts.empty()) {
        throw std::runtime_error("Levels file contains no levels: " + file_path);
    }

    return layouts;
}

LevelLayout LevelLayoutReader::read_level(std::istream& input,
    int& line_number) const {
    std::vector<std::string> words = read_required_words(input, line_number);
    expect_line(words, kSizeKeyword, 3, line_number);

    const int width = parse_integer(words[1], line_number);
    const int height = parse_integer(words[2], line_number);

    if ((width <= 0) || (height <= 0)) {
        fail(line_number, "Field size must be positive");
    }

    std::vector<std::vector<LevelLayout::CellSpec>> cells;

    for (int row = 0; row < height; ++row) {
        words = read_required_words(input, line_number);
        expect_line(words, kRowKeyword, 2, line_number);

        if (static_cast<int>(words[1].size()) != width) {
            fail(line_number, "Row length does not match field width");
        }

        std::vector<LevelLayout::CellSpec> row_cells;

        for (char symbol : words[1]) {
            row_cells.push_back(parse_cell(symbol, line_number));
        }

        cells.push_back(std::move(row_cells));
    }

    words = read_required_words(input, line_number);
    expect_line(words, kPlayerKeyword, 3, line_number);

    LevelLayout layout = create_layout(std::move(cells),
        parse_position(words[1], words[2], line_number), line_number);

    while (true) {
        words = read_required_words(input, line_number);

        if (words[0] == kEndKeyword) {
            break;
        }
        try {
            if (words[0] == kStatusKeyword) {
				expect_line(words, kStatusKeyword, 4, line_number);
				layout.add_status(parse_position(words[1], words[2], line_number),
					parse_status_type(words[3], line_number));
			}
			else if (words[0] == kEnemyKeyword) {
                expect_line(words, kEnemyKeyword, 5, line_number);
				layout.add_enemy(parse_position(words[1], words[2], line_number),
					parse_integer(words[3], line_number),
					parse_ability_type(words[4], line_number));
            }
			else {
				fail(line_number, "Unknown keyword: " + words[0]);
			}
		}

		catch (const std::invalid_argument& error) {
			fail(line_number, error.what());
		}
	}

	if (layout.get_enemies().empty()) {
		fail(line_number, "Level must contain at least one enemy");
	}

	return layout;
}

LevelLayout LevelLayoutReader::create_layout(
	std::vector<std::vector<LevelLayout::CellSpec>> cells,
	const Position& player_position, int line_number) const {
	try {
		return LevelLayout(std::move(cells), player_position);
	}
	catch (const std::invalid_argument& error) {
		fail(line_number, error.what());
	}
}

bool LevelLayoutReader::read_next_words(std::istream& input, int& line_number,
	std::vector<std::string>& words) const {
	std::string line;

	while (std::getline(input, line)) {
		++line_number;

		std::istringstream line_stream(line);
		words.clear();
		std::string word;

		while (line_stream >> word) {
			words.push_back(word);
		}

		if ((!words.empty()) && (words[0][0] != kCommentSymbol)) {
			return true;
		}
	}

	return false;
}

std::vector<std::string> LevelLayoutReader::read_required_words(
	std::istream& input, int& line_number) const {
	std::vector<std::string> words;

	if (!read_next_words(input, line_number, words)) {
		fail(line_number, "Unexpected end of file");
	}

	return words;
}

void LevelLayoutReader::expect_line(const std::vector<std::string>& words,
	const std::string& keyword, std::size_t words_count, int line_number) const {
	if ((words[0] != keyword) || (words.size() != words_count)) {
		fail(line_number, "Expected line '" + keyword + "' with "
			+ std::to_string(words_count - 1) + " parameter(s)");
	}
}

int LevelLayoutReader::parse_integer(const std::string& text,
	int line_number) const {
	try {
		std::size_t parsed_length = 0;
		const int value = std::stoi(text, &parsed_length);

		if (parsed_length == text.size()) {
			return value;
		}
	}
	catch (const std::logic_error&) {
	}

	fail(line_number, "Invalid number: " + text);
}

Position LevelLayoutReader::parse_position(const std::string& x_text,
	const std::string& y_text, int line_number) const {
	return Position(parse_integer(x_text, line_number),
		parse_integer(y_text, line_number));
}

LevelLayout::CellSpec LevelLayoutReader::parse_cell(char symbol,
	int line_number) const {
	switch (symbol) {
		case kPlainCellSymbol:
			return LevelLayout::CellSpec{true, 1};
		case kHardCellSymbol:
			return LevelLayout::CellSpec{true, 2};
		case kVeryHardCellSymbol:
		
			return LevelLayout::CellSpec{true, 3};
		case kWallSymbol:
			return LevelLayout::CellSpec{false, 1};
		default:
			fail(line_number, std::string("Unknown map symbol: ") + symbol);
	}
}

StatusType LevelLayoutReader::parse_status_type(const std::string& name,
	int line_number) const {
	if (name == "slowdown") {
		return StatusType::kSlowdown;
	}

	if (name == "overload") {
		return StatusType::kOverload;
	}

	if (name == "burning") {
		return StatusType::kBurning;
	}

	if (name == "shield") {
		return StatusType::kShield;
	}

	fail(line_number, "Unknown status: " + name);
}

EnemyAbilityType LevelLayoutReader::parse_ability_type(const std::string& name,
	int line_number) const {
	if (name == "healing") {
		return EnemyAbilityType::kHealing;
	}

	if (name == "teleportation") {
		return EnemyAbilityType::kTeleportation;
	}

	fail(line_number, "Unknown enemy ability: " + name);
}

void LevelLayoutReader::fail(int line_number, const std::string& message) const {
	throw std::runtime_error("Line " + std::to_string(line_number) + ": "
		+ message);
}