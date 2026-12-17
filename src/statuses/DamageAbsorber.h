#ifndef DAMAGE_ABSORBER_H
#define DAMAGE_ABSORBER_H

class DamageAbsorber {
public:
	virtual ~DamageAbsorber() = default;

	virtual int damage_after_shield(int damage) = 0;
};

#endif