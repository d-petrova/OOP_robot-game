#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include "Square.h"
#include "LevelLayout.h"
#include "StatusFactory.h"
#include <vector>
#include <memory>


class Game_field {
    int width_;
    int height_;
    int status_chance_percent_ = 0;
    static const int kMinSize = 5;
    static const int kMaxSize = 50;
    static const int kTwoStatusesShareDivisor = 4;
    static constexpr int kDefaultMovementCost = 1;


    std::vector<std::vector<Square>> squares_;
    StatusFactory status_factory_;

    void generate_unwalkable_squares();
    int generate_movement_cost();

    void validate_coordinates(int row, int column) const;

    void generate_square_statuses();
    
public:
    Game_field(int width, int height, int status_chance_percent);
    Game_field(int width, int height);
    explicit Game_field(const LevelLayout& layout);
    void add_status(int row, int column, StatusType status_type);

    int get_width() const;
    int get_height() const;
    const Square& get_square(int row, int column) const;
    Square& get_square(int row, int column);

    void set_walkable(int row, int column, bool walkable);
};

#endif