
#include "Bullet.h"
#include "player.h"
#include <Windows.h>
#include <cmath>

using namespace KamataEngine;

// 初期化
void Bullet::Initialize(KamataEngine::Vector3 position, KamataEngine::Model* ballModel, KamataEngine::Camera* camera, player* player, float speed, KamataEngine::Vector2 direction) {

	player_ = player;
	camera_ = camera;
	ballModel_ = ballModel;

	direction_ = direction;

	bulletWt_.Initialize();
	bulletWt_.translation_ = position;
	bulletWt_.scale_ = {0.5f, 0.5f, 0.5f};
	bulletWt_.TransferMatrix();
	bulletWt_.UpdateMatrix();

	speed_ = speed;
}

// 追尾弾の移動
void HomingBullet::Move() {

	waveTime_ += 1.0f / 60.0f;

	if (player_ == nullptr) {
		return;
	}

	// プレイヤーの位置を取得
	KamataEngine::Vector3 targetPosition = player_->GetPosition();

	// プレイヤーと弾の方向
	velocity_.x = targetPosition.x - bulletWt_.translation_.x;
	velocity_.y = targetPosition.y - bulletWt_.translation_.y;

	// 長さを求める
	float length = std::sqrt(velocity_.x * velocity_.x + velocity_.y * velocity_.y);

	if (length > 0.0f) {
		velocity_.x /= length;
		velocity_.y /= length;
	}

	float sideX = -velocity_.y;
	float sideY = velocity_.x;

	float wave = std::sin(waveTime_ * 3.0f) * 0.15f;

	// 移動
	bulletWt_.translation_.x += speed_ * (velocity_.x + sideX * wave);
	bulletWt_.translation_.y += speed_ * (velocity_.y + sideY * wave);
}

// 直線弾の移動
void StraightBullet::Move() {

	bulletWt_.translation_.x += direction_.x * speed_;
	bulletWt_.translation_.y += direction_.y * speed_;
}

// 初期位置更新
void Bullet::SetPosition(KamataEngine::Vector3 position) {
	bulletWt_.translation_ = position;
	bulletWt_.UpdateMatrix();
}

// 当たり判定
bool Bullet::CheckCollision() {

	if (player_ == nullptr) {
		return false;
	}

	KamataEngine::Vector3 playerPosition = player_->GetPosition();

	float dx = bulletWt_.translation_.x - playerPosition.x;
	float dy = bulletWt_.translation_.y - playerPosition.y;

	float distance = std::sqrt(dx * dx + dy * dy);

	return distance <= 1.0f;
}

// 更新
void Bullet::Update() {

	// 派生クラスの移動処理を呼び出す
	Move();

	if (!isHit_ && CheckCollision()) {

		if (player_ != nullptr) {
			player_->TakeDamage();
		}

		OutputDebugStringA("Hit!\n");
		isHit_ = true;
	}

	bulletWt_.UpdateMatrix();
}

// 描画
void Bullet::Draw() { ballModel_->Draw(bulletWt_, *camera_); }
