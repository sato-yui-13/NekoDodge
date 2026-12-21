
#pragma once
#include "EnemyAttack.h"

// 横一列の雨弾攻撃
class RainAttack : public EnemyAttack {
public:
	void Update() override;

private:
	float rainAttackTimer_ = 0.0f;
	bool isRainFired_ = false;
};
