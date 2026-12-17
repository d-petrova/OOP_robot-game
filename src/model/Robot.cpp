#include "Robot.h"
#include <stdexcept>
#include <utility>


Robot::Robot(int max_health, int max_energy, int attack_indicator, int rank_up_experience, bool enemy, int heal_amount, Position position, int speed)
    : cur_health_(0), max_health_(0), attack_indicator_(0),
      cur_energy_(0), max_energy_(0), cur_experience_(0),
      rank_up_experience_(0), enemy_(enemy), heal_amount_(0),
      rank_(1), position_(position), speed_(0) {   
    set_max_health(max_health);
    set_max_energy(max_energy);
    set_attack_indicator(attack_indicator);
    set_rank_up_experience(rank_up_experience);
    set_heal_amount(heal_amount);
    set_cur_health(max_health_);
    set_cur_energy(max_energy_);
    set_speed(speed);
}


void Robot::set_cur_health(int cur_health) {
    if ((cur_health < 0) || (cur_health > max_health_)) {
        throw std::out_of_range("Invalid current health");
    }

    cur_health_ = cur_health;
}

void Robot::set_max_health(int max_health) {
    if ((max_health <= 0) || (max_health < cur_health_)) {
        throw std::invalid_argument("Invalid maximum health");
    }

    max_health_ = max_health;
}

void Robot::set_attack_indicator(int attack_indicator) {
    if (attack_indicator <= 0) {
        throw std::invalid_argument("Invalid attack indicator");
    }

    attack_indicator_ = attack_indicator;
}

void Robot::set_cur_energy(int cur_energy) {
    if (cur_energy < 0 || cur_energy > max_energy_) {
        throw std::out_of_range("Invalid current energy");
    }

    cur_energy_ = cur_energy;
}

void Robot::set_max_energy(int max_energy) {
    if (max_energy <= 0 || max_energy < cur_energy_) {
        throw std::invalid_argument("Invalid maximum energy");
    }

    max_energy_ = max_energy;
}

void Robot::set_cur_experience(int cur_experience) {
    if (cur_experience < 0) {
        throw std::out_of_range("Invalid current experience");
    }

    cur_experience_ = cur_experience;
}

void Robot::set_rank_up_experience(int rank_up_experience){
    if (rank_up_experience <= 0) {
        throw std::invalid_argument("Invalid rank up experience");
    }

    rank_up_experience_ = rank_up_experience;
}

void Robot::set_heal_amount(int heal_amount) {
    if (heal_amount <= 0) {
        throw std::invalid_argument("Invalid heal amount");
    }

    heal_amount_ = heal_amount;
}

void Robot::set_position(const Position& position) {
    position_ = position;
}

void Robot::set_speed(int speed) {
    if (speed <= 0) {
        throw std::invalid_argument("Invalid speed");
    }

    speed_ = speed;
}

void Robot::set_rank(int rank) {
    if ((rank < 1) || (rank > kMaxRank)) {
        throw std::out_of_range("Invalid rank");
    }

    rank_ = rank;
}

int Robot::get_cur_health() const {
    return cur_health_;
}

int Robot::get_max_health() const {
    return max_health_;
}

int Robot::get_attack_indicator() const {
    return attack_indicator_;
}

int Robot::get_cur_energy() const {
    return cur_energy_;
}

int Robot::get_max_energy() const {
    return max_energy_;
}

int Robot::get_cur_experience() const {
    return cur_experience_;
}

int Robot::get_rank_up_experience() const {
    return rank_up_experience_;
}

bool Robot::get_enemy() const {
    return enemy_;
}

int Robot::get_heal_amount() const {
    return heal_amount_;
}

int Robot::get_rank() const {
    return rank_;
}

const Position& Robot::get_position() const {
    return position_;
}

int Robot::get_speed() const {
    return speed_;
}

Ability* Robot::get_ability(int index) const {
    if ((index < 0) || (index >= static_cast<int>(abilities_.size()))) {
        return nullptr;
    }

    return abilities_[index].get();
}

int Robot::get_abilities_count() const {
    return static_cast<int>(abilities_.size());
}

int Robot::get_statuses_count() const {
    return static_cast<int>(statuses_.size());
}

const Status& Robot::get_status(int index) const {
    if ((index < 0) || (index >= get_statuses_count())) {
        throw std::out_of_range("Invalid status index");
    }

    return *statuses_[index].status;
}

int Robot::restore_health(int amount) {
    if ((amount <= 0) || (cur_health_ >= max_health_)) {
        return 0;
    }

    int restored_amount = max_health_ - cur_health_;

    if (restored_amount > amount) {
        restored_amount = amount;
    }

    set_cur_health(cur_health_ + restored_amount);

    return restored_amount;
}

void Robot::act_with_robots(Robot& another_robot) {
	if (enemy_ != another_robot.get_enemy()) {
		act_with_robots(another_robot, attack_indicator_);
	}
	else if (!enemy_) {
		another_robot.restore_health(heal_amount_);
	}
}

void Robot::act_with_robots(Robot& another_robot, int damage) {
	if ((damage <= 0) ||
		(enemy_ == another_robot.get_enemy()) ||
		(another_robot.get_cur_health() <= 0)) {
		return;
	}

	int actual_damage = another_robot.receive_damage_after_shield(damage);

	if (!enemy_) {
		int experience_gain =
			actual_damage * kExperienceFromDamagePercent /
			kOneHundredPercent;

		set_cur_experience(cur_experience_ + experience_gain);

		try_rank_up();
	}
}

void Robot::try_rank_up() {
    while (rank_ < kMaxRank && cur_experience_ >= rank_up_experience_) {
        cur_experience_ -= rank_up_experience_;
        counts_rank_up_++;
        increase_rank();
    }
}

void Robot::increase_rank() {
    rank_++;

    rank_up_experience_ += rank_up_experience_ * kRankUpExperiencePercent / kOneHundredPercent;

    max_health_ += max_health_ * kRankUpPercent / kOneHundredPercent;
    max_energy_ += max_energy_ * kRankUpPercent / kOneHundredPercent;
    attack_indicator_ += attack_indicator_ * kRankUpPercent / kOneHundredPercent;

    cur_health_ += cur_health_ * kRankUpPercent / kOneHundredPercent;
    cur_energy_ += cur_energy_ * kRankUpPercent / kOneHundredPercent;

    if (cur_health_ > max_health_) cur_health_ = max_health_;
    if (cur_energy_ > max_energy_) cur_energy_ = max_energy_;
}

void Robot::promote_to_rank(int target_rank) {
    while (rank_ < target_rank && rank_ < kMaxRank) {
        increase_rank();
    }
}

int Robot::consume_counts_rank_up() {
	int counts = counts_rank_up_;
	counts_rank_up_ = 0;

	return counts;
}

bool Robot::spend_energy(int amount) {
	if ((amount <= 0) || (cur_energy_ < amount)) {
		return false;
	}

	set_cur_energy(cur_energy_ - amount);

	return true;
}

void Robot::restore_energy(int amount) {
    if (amount <= 0) {
        return;
    }

    int new_energy = cur_energy_ + amount;

    if (new_energy > max_energy_) {
        new_energy = max_energy_;
    }

    cur_energy_ = new_energy;
}

AbilityUseResult Robot::use_ability(Ability& ability, AbilityContext& context) {
    if (!context.belongs_to(*this)) {
        return AbilityUseResult::kInvalidTarget;
    }

    if (is_ability_blocked()) {
        consume_ability_blocks_from_statuses();

        return AbilityUseResult::kBlockedByOverload;
    }

    int energy_cost = ability.get_energy_cost();

    if (cur_energy_ < energy_cost) {
        return AbilityUseResult::kNotEnoughEnergy;
    }

    if (!ability.use(context)) {
        return AbilityUseResult::kInvalidTarget;
    }

    spend_energy(energy_cost);

    return AbilityUseResult::kUsed;
}

void Robot::add_ability(std::shared_ptr<Ability> ability) {
    if (ability == nullptr) {
        throw std::invalid_argument("Ability cannot be null");
    }

    abilities_.push_back(std::move(ability));
}


void Robot::add_status(std::shared_ptr<Status> status, bool is_new) {
    if (status == nullptr) {
        return;
    }

    for (ActiveStatus& active : statuses_) {
        if (active.status->get_type() == status->get_type()) {
            active.status->merge_statuses(*status);
            active.is_new = is_new;
            return;
        }
    }

    statuses_.push_back(ActiveStatus{std::move(status), is_new});
}


bool Robot::is_movement_blocked() const {
	for (const ActiveStatus& active : statuses_) {
		const MovementBlocker* blocker =
			dynamic_cast<const MovementBlocker*>(active.status.get());

		if ((blocker != nullptr) && blocker->is_blocks_movement()) {
			return true;
		}
	}

	return false;
}

bool Robot::is_ability_blocked() const {
	for (const ActiveStatus& active : statuses_) {
		const AbilityBlocker* blocker =
			dynamic_cast<const AbilityBlocker*>(active.status.get());

		if ((blocker != nullptr) && blocker->is_blocks_ability()) {
			return true;
		}
	}

	return false;
}

void Robot::apply_status_effects_at_beginning() {
	for (ActiveStatus& active : statuses_) {
		DamageOverTime* damage_source =
			dynamic_cast<DamageOverTime*>(active.status.get());

		if (damage_source == nullptr) {
			continue;
		}

		int damage = damage_source->apply_effect_at_beginning();

		if (damage > 0) {
			receive_damage_after_shield(damage);

			if (get_cur_health() <= 0) {
				break;
			}
		}
	}
}


void Robot::process_statuses_at_end() {
	for (ActiveStatus& active : statuses_) {
		if (active.is_new) {
			active.is_new = false;
			continue;
		}

		TurnEndProcessor* processor =
			dynamic_cast<TurnEndProcessor*>(active.status.get());

		if (processor != nullptr) {
			processor->process_status_at_end();
		}
	}

	remove_expired_statuses();
}

void Robot::clear_statuses() {
    statuses_.clear();
}

void Robot::consume_ability_blocks_from_statuses() {
	for (ActiveStatus& active : statuses_) {
		AbilityBlocker* blocker =
			dynamic_cast<AbilityBlocker*>(active.status.get());

		if ((blocker != nullptr) && blocker->is_blocks_ability()) {
			blocker->consume_ability_block();
		}
	}

	remove_expired_statuses();
}

int Robot::receive_damage_after_shield(int damage) {
	if ((damage <= 0) || (cur_health_ <= 0)) {
		return 0;
	}

	int remaining_damage = damage;

	for (ActiveStatus& active : statuses_) {
		DamageAbsorber* absorber =
			dynamic_cast<DamageAbsorber*>(active.status.get());

		if (absorber == nullptr) {
			continue;
		}

		remaining_damage = absorber->damage_after_shield(remaining_damage);

		if (remaining_damage <= 0) {
			remaining_damage = 0;
			break;
		}
	}

	if (remaining_damage > cur_health_) {
		remaining_damage = cur_health_;
	}

	cur_health_ -= remaining_damage;

	return remaining_damage;
}

void Robot::remove_expired_statuses() {
	for (std::size_t i = 0; i < statuses_.size();) {
		if (statuses_[i].status->is_expired()) {
			statuses_.erase(statuses_.begin() + i);
		}
		else {
			i++;
		}
	}
}