#ifndef ROBOT_H
#define ROBOT_H

#include "Position.h"
#include "Ability.h"
#include "AbilityContext.h"
#include "Status.h"
#include "MovementBlocker.h"
#include "AbilityBlocker.h"
#include "DamageOverTime.h"
#include "DamageAbsorber.h"
#include "TurnEndProcessor.h"
#include "AbilityUseResult.h"
#include <memory>
#include <vector>


class Robot {
    int cur_health_;
    int max_health_;
    int attack_indicator_;
    int cur_energy_;
    int max_energy_;
    int cur_experience_;
    int rank_up_experience_;
    bool enemy_;
    int heal_amount_;
    int rank_;
    int counts_rank_up_ = 0;
    Position position_;
    int speed_;
    std::vector<std::shared_ptr<Ability>> abilities_;
    struct ActiveStatus {
		std::shared_ptr<Status> status;
		bool is_new;
	};

	std::vector<ActiveStatus> statuses_;


    static const int kMaxRank = 4;
    static const int kRankUpPercent = 20;
    static const int kRankUpExperiencePercent = 25;
    static const int kExperienceFromDamagePercent = 30;
    static const int kOneHundredPercent = 100;

    void try_rank_up();
    void increase_rank();

    void remove_expired_statuses();
    
public:
    Robot(int max_health, int max_energy, int attack_indicator,
        int rank_up_experience, bool enemy, int heal_amount,
        Position position, int speed);


    void set_cur_health(int cur_health);
    void set_max_health(int max_health);
    void set_attack_indicator(int attack_indicator);
    void set_cur_energy(int cur_energy);
    void set_max_energy(int max_energy);
    void set_cur_experience(int cur_experience);
    void set_rank_up_experience(int rank_up_experience);
    void set_heal_amount(int heal_amount);
    void set_position(const Position& position);
    void set_speed(int speed);
    void set_rank(int rank);

    int get_cur_health() const;
    int get_max_health() const;
    int get_attack_indicator() const;
    int get_cur_energy() const;
    int get_max_energy() const;
    int get_cur_experience() const;
    int get_rank_up_experience() const;
    bool get_enemy() const;
    int get_heal_amount() const;
    int get_rank() const;
    const Position& get_position() const;
    int get_speed() const;
    Ability* get_ability(int index) const;
    int get_abilities_count() const;

    void act_with_robots(Robot& another_robot);
    void act_with_robots(Robot& another_robot, int damage);
    bool spend_energy(int amount);
    void restore_energy(int amount);
    int restore_health(int amount);

    AbilityUseResult use_ability(Ability& ability, AbilityContext& context);
    void add_ability(std::shared_ptr<Ability> ability);

    int consume_counts_rank_up();

    int get_statuses_count() const;
    const Status& get_status(int index) const;
    void add_status(std::shared_ptr<Status> status, bool is_new = true);
    bool is_movement_blocked() const;
    bool is_ability_blocked() const;
    void apply_status_effects_at_beginning();
    void process_statuses_at_end();
    void consume_ability_blocks_from_statuses();
    int receive_damage_after_shield(int damage);

    void promote_to_rank(int target_rank);
    void clear_statuses();
};

#endif