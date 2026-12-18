#ifndef DAMAGE_OVER_TIME_H
#define DAMAGE_OVER_TIME_H

class DamageOverTime {
public:
	virtual ~DamageOverTime() = default;

	virtual int apply_effect_at_beginning() = 0;
};

#endif