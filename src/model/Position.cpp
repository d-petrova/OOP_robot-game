#include "Position.h"

Position::Position(int coord_x, int coord_y)
    : coord_x_(coord_x), coord_y_(coord_y) {}

int Position::get_coord_x() const {
    return coord_x_;
}

int Position::get_coord_y() const {
    return coord_y_;
}

bool Position::operator==(const Position& other) const {
    return (coord_x_ == other.coord_x_) && (coord_y_ == other.coord_y_);
}