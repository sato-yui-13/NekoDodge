
#pragma once
#include "Bullet.h"
#include "KamataEngine.h"
#include <vector>

class player;

// 攻撃パターンの基底クラス
class EnemyAttack {
public:
	// 仮想デストラクタ
	virtual ~EnemyAttack();

	// 弾の更新・描画
	void UpdateBullets();
	void DrawBullets();

	// 攻撃設定
	virtual void SetMaxShotCount(int) {};
	virtual void SetRapidFire(bool) {};

	// 初期化
	virtual void Initialize(KamataEngine::WorldTransform* enemyWt, KamataEngine::Model* bulletModel, KamataEngine::Camera* camera, player* player);

	// 攻撃処理
	virtual void Update() = 0;

protected:
	// 追尾弾
	void FireHomingBullet(float speed);

	// 敵の位置から直線弾
	void FireStraightBullet(float speed, KamataEngine::Vector2 direction);

	// 指定位置から直線弾
	void FireStraightBullet(KamataEngine::Vector3 position, float speed, KamataEngine::Vector2 direction);

	// 共通データ
	KamataEngine::WorldTransform* enemyWt_ = nullptr;
	KamataEngine::Model* bulletModel_ = nullptr;
	KamataEngine::Camera* camera_ = nullptr;
	player* player_ = nullptr;

	std::vector<Bullet*> bullets_;
};
