
#pragma once
#include "KamataEngine.h"
#include <random>

class player;

class Bullet {
public:
	virtual ~Bullet() = default;

	// 初期化
	void Initialize(KamataEngine::Vector3 position, KamataEngine::Model* ballModel, KamataEngine::Camera* camera, player* player, float speed_, KamataEngine::Vector2 direction);

	// 初期位置更新
	void SetPosition(KamataEngine::Vector3 position);

	// 当たり判定
	bool CheckCollision();
	bool IsHit() const { return isHit_; }

	// 更新・描画
	void Update();
	void Draw();

protected:
	// 派生クラスで移動処理を実装
	virtual void Move() = 0;

	// モデル
	KamataEngine::Model* ballModel_ = nullptr;
	KamataEngine::Camera* camera_ = nullptr;

	// 弾の位置
	KamataEngine::WorldTransform bulletWt_;

	// スピード
	float speed_ = 0.05f;

	// 時間
	float waveTime_ = 0.0f;

	// 速度
	KamataEngine::Vector2 velocity_ = {0.1f, 0.1f};

	// プレイヤー
	player* player_ = nullptr;

	// 当たっているか
	bool isHit_ = false;

	// 弾の方向
	KamataEngine::Vector2 direction_ = {0.0f, 0.0f};
};

// 追尾弾
class HomingBullet : public Bullet {
protected:
	void Move() override;
};

// 直線弾
class StraightBullet : public Bullet {
protected:
	void Move() override;
};
