#include "FieldSerializer.h"

#include <stdexcept>

void FieldSerializer::write(const Game_field& game_field,
    std::ostream& output) const {
    output << "field " << game_field.get_width() << ' '
           << game_field.get_height() << '\n';

    for (int row = 0; row < game_field.get_height(); ++row) {
        for (int column = 0; column < game_field.get_width(); ++column) {
            const Square& square = game_field.get_square(row, column);

            output << "square " << square.get_walkable() << ' '
                   << square.get_movement_cost() << ' '
                   << square.get_statuses_count() << '\n';

            for (int i = 0; i < square.get_statuses_count(); ++i) {
                status_serializer_.write(square.get_status(i), output);
            }
        }
    }
}

Game_field FieldSerializer::read(SaveReader& reader) const {
    reader.expect_word("field");

    const int width = reader.read_positive_int("field width");
    const int height = reader.read_positive_int("field height");

    try {
        Game_field game_field(width, height);

        for (int row = 0; row < height; ++row) {
            for (int column = 0; column < width; ++column) {
                reader.expect_word("square");

                const bool walkable = reader.read_bool("square walkable flag");
                const int movement_cost = reader.read_positive_int(
                    "square movement cost");
                const int statuses_count = reader.read_int(0,
                    kMaxStatusesPerSquare, "square statuses count");

                Square& square = game_field.get_square(row, column);

                square.set_walkable(walkable);
                square.set_movement_cost(movement_cost);

                for (int i = 0; i < statuses_count; ++i) {
                    square.add_status_to_square(status_serializer_.read(reader));
                }
            }
        }

        return game_field;
    }
    catch (const std::logic_error& error) {
        reader.fail(error.what());
    }
}