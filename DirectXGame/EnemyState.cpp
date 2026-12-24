#include "EnemyState.h"
#include "Enemy.h"

// 入場状態
EnemyStateType EnemyEntranceState::Update(Enemy& enemy) {

	if (enemy.UpdateEntrance()) {
		return EnemyStateType::kActive;
	}

	return EnemyStateType::kEntrance;
}

// 戦闘状態
EnemyStateType EnemyActiveState::Update(Enemy& enemy) {

	enemy.UpdateActive();

	return EnemyStateType::kActive;
}

// 死亡状態
EnemyStateType EnemyDeadState::Update(Enemy&) { return EnemyStateType::kDead; }