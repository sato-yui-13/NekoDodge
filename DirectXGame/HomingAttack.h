
#pragma once
#include "EnemyAttack.h"

// 追尾攻撃クラス
class HomingAttack : public EnemyAttack {
public:
	// 攻撃処理
	void Update() override;

	// 発射設定
	void SetMaxShotCount(int count) override { maxShotCount_ = count; }

	void SetRapidFire(bool isRapid) override { isRapidFire_ = isRapid; }

private:
	float attackTimer_ = 0.0f;
	int shotCount_ = 0;
	bool isResting_ = false;
	int maxShotCount_ = 3;
	bool isRapidFire_ = false;
};
