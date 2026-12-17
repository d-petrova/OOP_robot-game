#include "Square.h"
#include <stdexcept>
#include <random>
#include <utility>

Square::Square(bool walkable, int movement_cost)
    : walkable_(walkable), movement_cost_(movement_cost) {}


void Square::set_walkable(bool walkable) {
    walkable_ = walkable;
}

void Square::set_movement_cost(int movement_cost) {
    if (movement_cost <= 0) {
        throw std::invalid_argument("Invalid movement cost");
    }


    movement_cost_ = movement_cost;
}

bool Square::get_walkable() const {
    return walkable_;
}

int Square::get_movement_cost() const {
    return movement_cost_;
}

int Square::get_statuses_count() const {
    return static_cast<int>(statuses_.size());
}

const Status& Square::get_status(int index) const {
    if ((index < 0) || (index >= get_statuses_count())) {
        throw std::out_of_range("Invalid status index");
    }

    return *statuses_[index];
}


void Square::add_status_to_square(std::shared_ptr<Status> status) {
    if (status == nullptr) {
        return;
    }

    statuses_.push_back(std::move(status));
}

std::shared_ptr<Status> Square::take_random_status_to_square() {
    if (statuses_.empty()) {
        return nullptr;
    }

    std::random_device random_device;
    std::mt19937 generator(random_device());

    std::uniform_int_distribution<std::size_t> distribution(
        0, statuses_.size() - 1);

    std::size_t index = distribution(generator);

    std::shared_ptr<Status> status = std::move(statuses_[index]);

    statuses_.erase(statuses_.begin() + index);

    return status;
}

std::vector<StatusType> Square::get_status_types() const {
    std::vector<StatusType> status_types;

    for (const std::shared_ptr<Status>& status : statuses_) {
        if (status != nullptr) {
            status_types.push_back(status->get_type());
        }
    }

    return status_types;
}