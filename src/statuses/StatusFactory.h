#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H

#include "Status.h"

#include <memory>
#include <vector>


class StatusFactory {
public:
    std::shared_ptr<Status> create_default(StatusType status_type) const;

    std::shared_ptr<Status> create_from_parameters(StatusType status_type,
        const std::vector<int>& parameters) const;

private:
    void expect_parameters_count(const std::vector<int>& parameters,
        std::size_t expected_count) const;

    static constexpr int kBurningDuration = 3;
    static constexpr int kBurningDamage = 5;
    static constexpr int kShieldAmount = 20;
};

#endif