#ifndef GAME_STATE_H
#define GAME_STATE_H

enum class GameState {
	kChoosingInitialAbility,
	kPlayerTurn,
	kChoosingAbility,
	kChoosingTargetDirection,
	kChoosingTargetDistance,
	kChoosingRankUpReward,
	kChoosingAbilityToUpgrade,
	kPlayerWon,
	kPlayerLost
};

#endif