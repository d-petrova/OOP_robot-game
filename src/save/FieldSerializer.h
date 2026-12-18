#ifndef FIELD_SERIALIZER_H
#define FIELD_SERIALIZER_H

#include "Game_field.h"
#include "SaveReader.h"
#include "StatusSerializer.h"

#include <ostream>

class FieldSerializer {
public:
    void write(const Game_field& game_field, std::ostream& output) const;
    Game_field read(SaveReader& reader) const;

private:
    static constexpr int kMaxStatusesPerSquare = 2;

    StatusSerializer status_serializer_;
};

#endif