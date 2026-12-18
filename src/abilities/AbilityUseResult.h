#ifndef ABILITY_USE_RESULT_H
#define ABILITY_USE_RESULT_H

enum class AbilityUseResult {
    kUsed,
    kBlockedByOverload,
    kNotEnoughEnergy,
    kInvalidTarget
};

#endif
