#ifndef POSITION_H
#define POSITION_H

class Position {
    int coord_x_;
    int coord_y_;

public:
    Position(int coord_x, int coord_y);

    int get_coord_x() const;
    int get_coord_y() const;
    bool operator==(const Position& other) const;
};

#endif