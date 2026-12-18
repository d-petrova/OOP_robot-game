#ifndef ABILITY_H
#define ABILITY_H
#include "AbilityType.h"

class AbilityContext;

enum class AbilityTargetType {
	kNone,
	kRobot,
	kPosition
};

class Ability {
public:
	virtual ~Ability() = default;

	virtual bool use(AbilityContext& context) = 0;
	virtual int get_energy_cost() const = 0;
	virtual const char* get_name() const = 0;

	virtual AbilityTargetType get_target_type() const = 0;
	virtual int get_range() const = 0;

	virtual void upgrade() = 0;
	virtual bool can_upgrade() const = 0;
	virtual int get_upgrade_count() const = 0;

	virtual AbilityType get_type() const = 0;
};

#endif