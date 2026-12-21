
#include "FanAttack.h"
#include "player.h"
#include <cmath>

// 扇型攻撃
void FanAttack::Update() {

	fanAttackTimer_ += 1.0f / 60.0f;

	if (fanAttackTimer_ > 1.0f) {

		// プレイヤーの位置を取得
		KamataEngine::Vector3 playerPosition = player_->GetPosition();

		float dx = playerPosition.x - enemyWt_->translation_.x;
		float dy = playerPosition.y - enemyWt_->translation_.y;

		float length = std::sqrt(dx * dx + dy * dy);

		if (length > 0.0f) {
			dx /= length;
			dy /= length;
		}

		// 角度
		float angle = std::atan2(dy, dx);

		// 5方向に発射
		for (int i = 0; i < 5; i++) {

			float offset = (i - 2) * 15.0f * 3.14159265f / 180.0f;
			float bulletAngle = angle + offset;

			KamataEngine::Vector2 direction;
			direction.x = std::cos(bulletAngle);
			direction.y = std::sin(bulletAngle);

			FireStraightBullet(0.08f, direction);
		}

		fanAttackTimer_ = 0.0f;
	}

	// 弾の更新
	UpdateBullets();
}
