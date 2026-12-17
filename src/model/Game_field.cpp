#include "Game_field.h"
#include <stdexcept>
#include <random>

const int Game_field::kTwoStatusesShareDivisor;


Game_field::Game_field(int width, int height)
    : width_(width), height_(height) {
    if ((width < kMinSize) || (width > kMaxSize) || (height < kMinSize) || (height > kMaxSize)) {
        throw std::invalid_argument("Invalid field size");
    }

    squares_.resize(height_);

    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            squares_[row].emplace_back(true, kDefaultMovementCost);
        }
    }
}

Game_field::Game_field(int width, int height, int status_chance_percent)
    : Game_field(width, height) {
    if ((status_chance_percent < 0) || (status_chance_percent > 100)) {
        throw std::invalid_argument("Invalid status chance");
    }

    status_chance_percent_ = status_chance_percent;

    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            squares_[row][column].set_movement_cost(generate_movement_cost());
        }
    }

    generate_unwalkable_squares();
    generate_square_statuses();
}

Game_field::Game_field(const LevelLayout& layout)
    : Game_field(layout.get_width(), layout.get_height()) {
    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            const LevelLayout::CellSpec& cell = layout.get_cell(row, column);

            squares_[row][column].set_walkable(cell.walkable);
            squares_[row][column].set_movement_cost(cell.movement_cost);
        }
    }

    for (const LevelLayout::StatusSpec& status : layout.get_statuses()) {
        add_status(status.position.get_coord_y(),
            status.position.get_coord_x(), status.type);
    }
}

int Game_field::get_width() const {
    return width_;
}

int Game_field::get_height() const {
    return height_;
}

void Game_field::validate_coordinates(int row, int column) const {
	if ((row < 0) || (row >= height_)
		|| (column < 0) || (column >= width_)) {
		throw std::out_of_range("Invalid square coordinates");
	}
}

const Square& Game_field::get_square(int row, int column) const {
	validate_coordinates(row, column);

	return squares_[row][column];
}

Square& Game_field::get_square(int row, int column) {
	validate_coordinates(row, column);

	return squares_[row][column];
}

void Game_field::set_walkable(int row, int column, bool walkable) {
	validate_coordinates(row, column);

	squares_[row][column].set_walkable(walkable);
}

void Game_field::generate_unwalkable_squares() {
    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_int_distribution<int> distribution(1, 100);

    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            if (distribution(generator) <= 8) {
                squares_[row][column].set_walkable(false);
            }
        }
    }
}

int Game_field::generate_movement_cost() {
    static std::random_device random_device;
    static std::mt19937 generator(random_device());
    std::uniform_int_distribution<int> distribution(1, 100);

    int random_number = distribution(generator);

    if (random_number <= 90) {
        return 1;
    }

    if (random_number <= 97) {
        return 2;
    }

    return 3;
}

void Game_field::generate_square_statuses() {
    std::random_device random_device;
    std::mt19937 generator(random_device());

    std::uniform_int_distribution<int> count_distribution(1, 100);
    std::uniform_int_distribution<int> type_distribution(0, 3);

    for (int row = 0; row < height_; ++row) {
        for (int column = 0; column < width_; ++column) {
            int random_number = count_distribution(generator);
            int statuses_count = 0;

            const int two_statuses_chance = status_chance_percent_ / kTwoStatusesShareDivisor;
            const int one_status_chance = status_chance_percent_ - two_statuses_chance;

            if (random_number <= one_status_chance) {
                statuses_count = 1;
            }
            else if (random_number <= status_chance_percent_) {
                statuses_count = 2;
            }

            for (int i = 0; i < statuses_count; ++i) {
                const StatusType status_type = static_cast<StatusType>(
                    type_distribution(generator));

                squares_[row][column].add_status_to_square(
                    status_factory_.create_default(status_type));
            }
        }
    }
}

void Game_field::add_status(int row, int column, StatusType status_type) {
    validate_coordinates(row, column);
    squares_[row][column].add_status_to_square(status_factory_.create_default(status_type));
}
