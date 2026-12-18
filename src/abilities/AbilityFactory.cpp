#include "AbilityFactory.h"

#include "Healing.h"
#include "StrikeAround.h"
#include "Strike_long_range.h"
#include "Teleportation.h"

#include <stdexcept>

AbilityFactory::AbilityFactory()
    : all_types_{
        AbilityType::kHealing,
        AbilityType::kStrikeAround,
        AbilityType::kStrikeLongRange,
        AbilityType::kTeleportation} {
}

std::shared_ptr<Ability> AbilityFactory::create(AbilityType ability_type) const {
    switch (ability_type) {
        case AbilityType::kHealing:
            return std::make_shared<Healing>(kHealAmount, kHealEnergyCost);

        case AbilityType::kStrikeAround:
            return std::make_shared<StrikeAround>(kStrikeAroundEnergyCost);

        case AbilityType::kStrikeLongRange:
            return std::make_shared<Strike_long_range>(
                kStrikeLongRangeDamage, kStrikeLongRangeEnergyCost);

        case AbilityType::kTeleportation:
            return std::make_shared<Teleportation>(kTeleportationEnergyCost);
    }

    throw std::invalid_argument("Unknown ability type");
}

const std::vector<AbilityType>& AbilityFactory::get_all_types() const {
    return all_types_;
}