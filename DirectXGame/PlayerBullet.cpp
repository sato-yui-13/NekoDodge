#include "PlayerBullet.h"

void PlayerBullet::Initialize(KamataEngine::Model* playerBollModel, KamataEngine::Camera* camera, KamataEngine::Vector2 direction, KamataEngine::Vector3 position) {

	camera_ = camera;
	direction_ = direction;

	// モデル
	playerBollModel_ = playerBollModel;
	playerBollWt_.Initialize();
	playerBollWt_.scale_ = {0.5f, 0.5f, 0.5f};
	playerBollWt_.translation_ = position;
	playerBollWt_.TransferMatrix();
	playerBollWt_.UpdateMatrix();
}

//弾の位置
KamataEngine::Vector3 PlayerBullet::GetPosition() const { return playerBollWt_.translation_; }

//弾が当たったら消える関数
void PlayerBullet::SetDead() { bulletDead_ = true; }

//アップデート
void PlayerBullet::Update() { 
	//移動
	playerBollWt_.translation_.x += direction_.x * speed_;
	playerBollWt_.translation_.y += direction_.y * speed_;

	playerBollWt_.TransferMatrix();
	playerBollWt_.UpdateMatrix();
}

//描画
void PlayerBullet::Draw() { playerBollModel_->Draw(playerBollWt_, *camera_); }
