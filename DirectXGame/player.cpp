#include "player.h"
#include <Windows.h>
#include <cmath>
#include <string>
using namespace KamataEngine;

player::~player() {

	// プレイヤー弾の解放
	for (PlayerBullet* bullet : playerBullets_) {
		delete bullet;
	}

	playerBullets_.clear();

	// 弾モデルの解放
	delete playerBulletModel_;
	playerBulletModel_ = nullptr;
}

void player::Initialize(KamataEngine::Model* playerModel, KamataEngine::Camera* camera) {
	camera_ = camera;

	// プレイヤーモデル
	playerModel_ = playerModel;
	playerWt_.Initialize();
	playerWt_.translation_ = {-10.0f, -7.0f, 0.0f};
	playerWt_.TransferMatrix();
	playerWt_.UpdateMatrix();

	// 登場の初期位置
	isEntrance_ = true;
	entranceStart_.x = playerWt_.translation_.x;
	entranceStart_.y = playerWt_.translation_.y;

	playerBulletModel_ = Model::CreateFromOBJ("playerBoll", true);
	// PlayerBullet* PlayerBullet_ = new PlayerBullet();
	// PlayerBullet_->Initialize(playerBulletModel_, camera, direction_, playerWt_.translation_);
}

void player::InputMove() {
	auto* input = Input::GetInstance();

	constexpr float kSlowMoveScale = 0.4f;
	const float moveScale = input->PushKey(DIK_LSHIFT) ? kSlowMoveScale : 1.0f;

	// 左右
	if (input->PushKey(DIK_D)) {
		playerWt_.translation_.x += velocity_.x * moveScale;

		playerWt_.rotation_.z = 1.0f;
		direction_.x = 1.0f;
		direction_.y = 0.0f;
	}

	if (input->PushKey(DIK_A)) {
		playerWt_.translation_.x -= velocity_.x * moveScale;

		playerWt_.rotation_.z = -1.0f;
		direction_.x = -1.0f;
		direction_.y = 0.0f;
	}

	// 前後
	if (input->PushKey(DIK_W)) {
		playerWt_.translation_.y += velocity_.y * moveScale;

		playerWt_.rotation_.z = -1.0f;
		direction_.x = 0.0f;
		direction_.y = 1.0f;
	}

	if (input->PushKey(DIK_S)) {
		playerWt_.translation_.y -= velocity_.y * moveScale;

		playerWt_.rotation_.z = -1.0f;
		direction_.x = 0.0f;
		direction_.y = -1.0f;
	}
}

void player::UpdateAim() {
	auto* input = Input::GetInstance();
	const Vector2& mousePosition = input->GetMousePosition();

	float halfHeight = 10.0f * std::tan(camera_->fovAngleY / 2.0f);
	float halfWidth = halfHeight * camera_->aspectRatio;

	// 座標変換
	float worldX = mousePosition.x / 1280.0f * (2 * halfWidth) - halfWidth;
	float worldY = halfHeight - mousePosition.y / 720.0f * (2 * halfHeight);

	// 距離
	float dx = worldX - playerWt_.translation_.x;
	float dy = worldY - playerWt_.translation_.y;

	// 正規化
	float length = std::sqrt(dx * dx + dy * dy);

	// 方向の更新
	if (length > 0.0f) {
		direction_.x = dx / length;
		direction_.y = dy / length;
	}

	// 機体の回転
	float angle = std::atan2(direction_.y, direction_.x);

	// Y軸プラスを正面にするための補正
	playerWt_.rotation_.z = angle - 3.14159265f / 2.0f;

	
	
}

void player::Attack() {

	auto* input = Input::GetInstance();

	if (input->IsTriggerMouse(0)) {

		// マウス方向を取得
		Vector2 direction = direction_;

		// 弾を生成
		PlayerBullet* PlayerBullet_ = new PlayerBullet();

		PlayerBullet_->Initialize(playerBulletModel_, camera_, direction, playerWt_.translation_);

		playerBullets_.push_back(PlayerBullet_);
	}
}

void player::UpdateEntrance() {

	entranceTimer_ += 1.0f / 60.0f;

	float timer_ = entranceTimer_ / entranceDuration_;

	if (timer_ > 1.0f) {
		timer_ = 1.0f;
		isEntrance_ = false;
	}

	float easeTimer_ = 1.0f - (1.0f - timer_) * (1.0f - timer_);

	float x = entranceStart_.x + (entranceEnd_.x - entranceStart_.x) * easeTimer_;

	float y = entranceStart_.y + (entranceEnd_.y - entranceStart_.y) * easeTimer_;

	playerWt_.translation_.x = x;
	playerWt_.translation_.y = y;
}



#pragma region CheckTutorialInput
// void player::CheckTutorialInput() {

//	if (!isTutorial) {
//
//		if (Input::GetInstance()->PushKey(DIK_D)) {
//			playerWt_.translation_.x += velocity_.x;
//		}
//
//		if (Input::GetInstance()->PushKey(DIK_A)) {
//			playerWt_.translation_.x -= velocity_.x;
//		}
//
//		// 前後
//		if (Input::GetInstance()->PushKey(DIK_W)) {
//			playerWt_.translation_.y += velocity_.y;
//		}
//
//		if (Input::GetInstance()->PushKey(DIK_S)) {
//			playerWt_.translation_.y -= velocity_.y;
//		}
//	}
//}
#pragma endregion

void player::TakeDamage() {

	

	if (invincibleTimer_ > 0.0f) {
		return;
	}
	
	hp_--;
	damageTimer_ = 1.0f;
	blinkTimer_ = 0.0f;
	isVisible_ = true;
	invincibleTimer_ = 5.0f;
}
bool player::IsDead() const { return hp_ <= 0; }
void player::SetTargetPosition(KamataEngine::Vector3 position) { targetPosition_ = position; }
void player::Update() {

	

	// 被弾時の点滅
	if (damageTimer_ > 0.0f) {

		damageTimer_ -= 1.0f / 60.0f;
		blinkTimer_ += 1.0f / 60.0f;

		if (blinkTimer_ >= 0.1f) {
			blinkTimer_ = 0.0f;
			isVisible_ = !isVisible_;
		}

		if (damageTimer_ <= 0.0f) {
			damageTimer_ = 0.0f;
			isVisible_ = true;
		}

	} else {
		isVisible_ = true;
	}


	if (invincibleTimer_ > 0.0f) {
		invincibleTimer_ -= 1.0f / 60.0f;
	}


	if (isEntrance_) {
		// 入場
		UpdateEntrance();
	} else {

		// キー入力
		InputMove();

		UpdateAim();
		Attack();
		// CheckTutorialInput();
	}
	for (int i = 0; i < playerBullets_.size(); i++) {
		playerBullets_[i]->Update();
		// 弾のUpdate
	}

	playerWt_.UpdateMatrix();
}

void player::Draw() {

	if (isVisible_) {
		playerModel_->Draw(playerWt_, *camera_);
	}

	for (int i = 0; i < playerBullets_.size(); i++) {
		playerBullets_[i]->Draw();
	}

}
