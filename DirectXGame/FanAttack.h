
#pragma once
#include "EnemyAttack.h"

// 扇型攻撃クラス
class FanAttack : public EnemyAttack {
public:
	// 攻撃処理
	void Update() override;

private:
	// 発射間隔
	float fanAttackTimer_ = 0.0f;
};
