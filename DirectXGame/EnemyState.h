#pragma once

class Enemy;

// 敵の状態の種類
enum class EnemyStateType { kEntrance, kActive, kDead };

class EnemyState {
public:
	virtual ~EnemyState() = default;

	// 状態ごとの更新・遷移判断
	virtual EnemyStateType Update(Enemy& enemy) = 0;

	// 被弾時の遷移判断
	virtual EnemyStateType OnDamage() const { return EnemyStateType::kDead; }
};

// 入場状態
class EnemyEntranceState : public EnemyState {
public:
	EnemyStateType Update(Enemy& enemy) override;
};

// 戦闘状態
class EnemyActiveState : public EnemyState {
public:
	EnemyStateType Update(Enemy& enemy) override;
};

// 死亡状態
class EnemyDeadState : public EnemyState {
public:
	EnemyStateType Update(Enemy& enemy) override;
};