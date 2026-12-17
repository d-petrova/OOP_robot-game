#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H

#include "Ability.h"
#include "AbilityType.h"

#include <memory>
#include <vector>

class AbilityFactory {
public:
    AbilityFactory();

    std::shared_ptr<Ability> create(AbilityType ability_type) const;
    const std::vector<AbilityType>& get_all_types() const;

private:
    static constexpr int kHealAmount = 10;
    static constexpr int kHealEnergyCost = 20;
    static constexpr int kStrikeAroundEnergyCost = 20;
    static constexpr int kStrikeLongRangeDamage = 25;
    static constexpr int kStrikeLongRangeEnergyCost = 30;
    static constexpr int kTeleportationEnergyCost = 15;

    std::vector<AbilityType> all_types_;
};

#endif