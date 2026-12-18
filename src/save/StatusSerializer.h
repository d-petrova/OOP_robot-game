#ifndef STATUS_SERIALIZER_H
#define STATUS_SERIALIZER_H

#include "SaveReader.h"
#include "Status.h"
#include "StatusFactory.h"

#include <memory>
#include <ostream>


class StatusSerializer {
public:
    void write(const Status& status, std::ostream& output) const;
    std::shared_ptr<Status> read(SaveReader& reader) const;

private:
    static constexpr int kMaxTypeValue = 100;
    static constexpr int kMaxParametersCount = 8;

    StatusFactory status_factory_;
};

#endif