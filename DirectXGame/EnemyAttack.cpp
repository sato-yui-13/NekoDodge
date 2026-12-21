
#include "EnemyAttack.h"
#include "player.h"
#include <algorithm>

// デストラクタ
EnemyAttack::~EnemyAttack() {

	for (Bullet* bullet : bullets_) {
		delete bullet;
	}

	bullets_.clear();
}

// 初期化
void EnemyAttack::Initialize(KamataEngine::WorldTransform* enemyWt, KamataEngine::Model* bulletModel, KamataEngine::Camera* camera, player* player) {

	enemyWt_ = enemyWt;
	bulletModel_ = bulletModel;
	camera_ = camera;
	player_ = player;
}

// 追尾弾生成
void EnemyAttack::FireHomingBullet(float speed) {

	Bullet* bullet = new HomingBullet();

	bullet->Initialize(enemyWt_->translation_, bulletModel_, camera_, player_, speed, KamataEngine::Vector2{0.0f, 0.0f});

	bullets_.push_back(bullet);
}

// 敵の位置から直線弾生成
void EnemyAttack::FireStraightBullet(float speed, KamataEngine::Vector2 direction) {

	Bullet* bullet = new StraightBullet();

	bullet->Initialize(enemyWt_->translation_, bulletModel_, camera_, player_, speed, direction);

	bullets_.push_back(bullet);
}

// 指定位置から直線弾生成
void EnemyAttack::FireStraightBullet(KamataEngine::Vector3 position, float speed, KamataEngine::Vector2 direction) {

	Bullet* bullet = new StraightBullet();

	bullet->Initialize(position, bulletModel_, camera_, player_, speed, direction);

	bullets_.push_back(bullet);
}

// 弾の更新
void EnemyAttack::UpdateBullets() {

	for (Bullet* bullet : bullets_) {
		bullet->Update();
	}

	bullets_.erase(
	    std::remove_if(
	        bullets_.begin(), bullets_.end(),
	        [](Bullet* bullet) {
		        if (bullet->IsHit()) {
			        delete bullet;
			        return true;
		        }

		        return false;
	        }),
	    bullets_.end());
}

// 弾の描画
void EnemyAttack::DrawBullets() {

	for (Bullet* bullet : bullets_) {
		bullet->Draw();
	}
}
