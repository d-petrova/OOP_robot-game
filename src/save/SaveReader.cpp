#include "SaveReader.h"

#include <limits>
#include <stdexcept>


SaveReader::SaveReader(std::istream& input)
    : input_(input) {
}

std::string SaveReader::read_word(const std::string& what) {
    std::string word;

    if (!(input_ >> word)) {
        fail("unexpected end of file, expected " + what);
    }

    return word;
}


void SaveReader::expect_word(const std::string& expected_word) {
    const std::string word = read_word("'" + expected_word + "'");

    if (word != expected_word) {
        fail("expected '" + expected_word + "' but found '" + word + "'");
    }
}

int SaveReader::read_int(int min_value, int max_value, const std::string& what) {
    const std::string word = read_word(what);

    try {
        std::size_t parsed_length = 0;
        const int value = std::stoi(word, &parsed_length);

        if (parsed_length == word.size()) {
            if ((value < min_value) || (value > max_value)) {
                if (max_value == std::numeric_limits<int>::max()) {
                    fail(what + " must be at least " + std::to_string(min_value));
                }

                fail(what + " must be between " + std::to_string(min_value)
                    + " and " + std::to_string(max_value));
            }

            return value;
        }
    }
    catch (const std::logic_error&) {
    }

    fail("invalid number for " + what + ": " + word);
}

int SaveReader::read_positive_int(const std::string& what) {
    return read_int(1, std::numeric_limits<int>::max(), what);
}

bool SaveReader::read_bool(const std::string& what) {
    return read_int(0, 1, what) == 1;
}

void SaveReader::fail(const std::string& message) const {
    throw std::runtime_error("Invalid save file: " + message);
}