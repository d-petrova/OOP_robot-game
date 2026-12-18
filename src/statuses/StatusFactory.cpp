#include "StatusFactory.h"

#include "Burning.h"
#include "Overload.h"
#include "Shield.h"
#include "Slowdown.h"

#include <stdexcept>

std::shared_ptr<Status> StatusFactory::create_default(
    StatusType status_type) const {
    switch (status_type) {
        case StatusType::kSlowdown:
            return std::make_shared<Slowdown>();

        case StatusType::kOverload:
            return std::make_shared<Overload>();

        case StatusType::kBurning:
            return std::make_shared<Burning>(kBurningDuration, kBurningDamage);

        case StatusType::kShield:
            return std::make_shared<Shield>(kShieldAmount);
    }

    throw std::invalid_argument("Unknown status type");
}

std::shared_ptr<Status> StatusFactory::create_from_parameters(
    StatusType status_type, const std::vector<int>& parameters) const {
    switch (status_type) {
        case StatusType::kSlowdown:
            expect_parameters_count(parameters, 1);
            return std::make_shared<Slowdown>(parameters[0]);

        case StatusType::kOverload:
            expect_parameters_count(parameters, 0);
            return std::make_shared<Overload>();

        case StatusType::kBurning:
            expect_parameters_count(parameters, 2);
            return std::make_shared<Burning>(parameters[0], parameters[1]);

        case StatusType::kShield:
            expect_parameters_count(parameters, 1);
            return std::make_shared<Shield>(parameters[0]);
    }

    throw std::invalid_argument("Unknown status type");
}

void StatusFactory::expect_parameters_count(const std::vector<int>& parameters,
    std::size_t expected_count) const {
    if (parameters.size() != expected_count) {
        throw std::invalid_argument("Wrong number of status parameters");
    }
}