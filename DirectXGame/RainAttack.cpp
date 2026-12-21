
#include "RainAttack.h"

// 横一列の雨弾
void RainAttack::Update() {

	rainAttackTimer_ += 1.0f / 60.0f;

	if (!isRainFired_ && rainAttackTimer_ > 1.0f) {

		KamataEngine::Vector2 direction = {0.0f, -1.0f};

		KamataEngine::Vector3 bulletPosition = {-8.0f, 5.0f, 0.0f};

		for (int i = 0; i < 10; i++) {

			bulletPosition.x = -8.0f + 1.5f * i;

			FireStraightBullet(bulletPosition, 0.08f, direction);
		}

		isRainFired_ = true;
		rainAttackTimer_ = 0.0f;
	}

	UpdateBullets();
}
