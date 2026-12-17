#ifndef LEVEL_LAYOUT_READER_H
#define LEVEL_LAYOUT_READER_H

#include "EnemyAbilityType.h"
#include "LevelLayout.h"
#include "Status.h"

#include <cstddef>
#include <istream>
#include <string>
#include <vector>


class LevelLayoutReader {
public:
    std::vector<LevelLayout> read_from_file(const std::string& file_path) const;
    
private:
    LevelLayout read_level(std::istream& input, int& line_number) const;
    LevelLayout create_layout(std::vector<std::vector<LevelLayout::CellSpec>> cells,
        const Position& player_position, int line_number) const;
    
    bool read_next_words(std::istream& input, int& line_number,
        std::vector<std::string>& words) const;
    std::vector<std::string> read_required_words(std::istream& input,
        int& line_number) const;
    void expect_line(const std::vector<std::string>& words,
        const std::string& keyword, std::size_t words_count,
        int line_number) const;
    
    int parse_integer(const std::string& text, int line_number) const;
    Position parse_position(const std::string& x_text,
        const std::string& y_text, int line_number) const;
    LevelLayout::CellSpec parse_cell(char symbol, int line_number) const;
    StatusType parse_status_type(const std::string& name, int line_number) const;
    EnemyAbilityType parse_ability_type(const std::string& name, int line_number) const;

    [[noreturn]] void fail(int line_number, const std::string& message) const;
    
    static constexpr const char* kLevelKeyword = "level";
    static constexpr const char* kSizeKeyword = "size";
    static constexpr const char* kRowKeyword = "row";
    static constexpr const char* kPlayerKeyword = "player";
    static constexpr const char* kStatusKeyword = "status";
    static constexpr const char* kEnemyKeyword = "enemy";
    static constexpr const char* kEndKeyword = "end";
    static constexpr char kCommentSymbol = ';';
    
    static constexpr char kPlainCellSymbol = '.';
    static constexpr char kWallSymbol = '#';
    static constexpr char kHardCellSymbol = '2';
    static constexpr char kVeryHardCellSymbol = '3';
};

#endif