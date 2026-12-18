#include "AbilitySerializer.h"

void AbilitySerializer::write(const Ability& ability, std::ostream& output) const {
    output << "ability " << static_cast<int>(ability.get_type()) << ' '
           << ability.get_upgrade_count() << '\n';
}

std::shared_ptr<Ability> AbilitySerializer::read(SaveReader& reader) const {
    reader.expect_word("ability");

    const AbilityType ability_type = parse_type(
        reader.read_int(0, kMaxTypeValue, "ability type"), reader);
    const int upgrade_count = reader.read_int(0, kMaxUpgradeCount,
        "ability upgrade count");

    std::shared_ptr<Ability> ability = ability_factory_.create(ability_type);

    for (int i = 0; i < upgrade_count; ++i) {
        if (!ability->can_upgrade()) {
            reader.fail("too many upgrades for ability "
                + std::string(ability->get_name()));
        }

        ability->upgrade();
    }

    return ability;
}

AbilityType AbilitySerializer::parse_type(int type_value,
    SaveReader& reader) const {
    for (AbilityType ability_type : ability_factory_.get_all_types()) {
        if (static_cast<int>(ability_type) == type_value) {
            return ability_type;
        }
    }

    reader.fail("unknown ability type: " + std::to_string(type_value));
}