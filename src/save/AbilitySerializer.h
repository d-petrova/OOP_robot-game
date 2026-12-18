#ifndef ABILITY_SERIALIZER_H
#define ABILITY_SERIALIZER_H

#include "Ability.h"
#include "AbilityFactory.h"
#include "SaveReader.h"

#include <memory>
#include <ostream>

 
class AbilitySerializer {
public:
    void write(const Ability& ability, std::ostream& output) const;
    std::shared_ptr<Ability> read(SaveReader& reader) const;

private:
    AbilityType parse_type(int type_value, SaveReader& reader) const;

    static constexpr int kMaxTypeValue = 100;
    static constexpr int kMaxUpgradeCount = 100;

    AbilityFactory ability_factory_;
};

#endif