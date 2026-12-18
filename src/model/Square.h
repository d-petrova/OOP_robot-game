#ifndef SQUARE_H
#define SQUARE_H

#include "Status.h"
#include <memory>
#include <vector>

class Square {
    bool walkable_;
    int movement_cost_;
    std::vector<std::shared_ptr<Status>> statuses_;

public:
    Square(bool walkable, int movement_cost);

    void set_walkable(bool walkable);
    void set_movement_cost(int movement_cost);

    bool get_walkable() const;
    int get_movement_cost() const;
    int get_statuses_count() const;
    const Status& get_status(int index) const;

    void add_status_to_square(std::shared_ptr<Status> status);
    std::shared_ptr<Status> take_random_status_to_square();
    std::vector<StatusType> get_status_types() const;
};

#endif
