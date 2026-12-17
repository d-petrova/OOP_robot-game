#include "StatusSerializer.h"

#include <stdexcept>
#include <vector>



void StatusSerializer::write(const Status& status, std::ostream& output) const {
    const std::vector<int> parameters = status.get_parameters();

    output << "status " << static_cast<int>(status.get_type()) << ' '
           << parameters.size();

    for (int parameter : parameters) {
        output << ' ' << parameter;
    }

    output << '\n';
}

std::shared_ptr<Status> StatusSerializer::read(SaveReader& reader) const {
    reader.expect_word("status");

    const int type_value = reader.read_int(0, kMaxTypeValue, "status type");
    const int parameters_count = reader.read_int(0, kMaxParametersCount,
        "status parameters count");

    std::vector<int> parameters;

    for (int i = 0; i < parameters_count; ++i) {
        parameters.push_back(reader.read_positive_int("status parameter"));
    }

    try {
        return status_factory_.create_from_parameters(
            static_cast<StatusType>(type_value), parameters);
    }
    catch (const std::invalid_argument& error) {
        reader.fail(error.what());
    }
}