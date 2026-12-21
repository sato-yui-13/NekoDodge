
#include "HomingAttack.h"

// 追尾攻撃の更新
void HomingAttack::Update() {

	attackTimer_ += 1.0f / 60.0f;

	int maxShots = isRapidFire_ ? 5 : maxShotCount_;

	float attackInterval = isRapidFire_ ? 0.1f : 0.3f;

	if (isResting_) {

		// 1秒休憩
		if (attackTimer_ >= 1.0f) {
			isResting_ = false;
			shotCount_ = 0;
			attackTimer_ = 0.0f;
		}

	} else {

		// 弾を発射
		if (shotCount_ < maxShots && attackTimer_ >= attackInterval) {

			FireHomingBullet(isRapidFire_ ? 0.08f : 0.05f);

			shotCount_++;
			attackTimer_ = 0.0f;
		}

		// 最大発射数に達したら休憩
		if (shotCount_ >= maxShots) {
			isResting_ = true;
			attackTimer_ = 0.0f;
		}
	}

	// 弾の更新
	UpdateBullets();
}
