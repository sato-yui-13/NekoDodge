#include "Enemy.h"
#include "FanAttack.h"
#include "HomingAttack.h"
#include "RainAttack.h"
#include "player.h"

#include <cmath>

using namespace KamataEngine;

Enemy::~Enemy() {

	delete enemyAttack_;
	enemyAttack_ = nullptr;

	delete bollModel_;
	bollModel_ = nullptr;
}

// 初期化
void Enemy::Initialize(KamataEngine::Model* enemyModel, KamataEngine::Camera* camera, player* player, KamataEngine::Vector3 position, bool isFirstEnemy) {

	player_ = player;
	camera_ = camera;
	isFirstEnemy_ = isFirstEnemy;

	// 敵モデル
	enemyModel_ = enemyModel;

	enemyWt_.Initialize();
	enemyWt_.translation_ = position;

	// 入場方向
	entranceDirection_.x = -position.x;
	entranceDirection_.y = -position.y;

	float length = sqrtf(entranceDirection_.x * entranceDirection_.x + entranceDirection_.y * entranceDirection_.y);

	if (length > 0.0f) {
		entranceDirection_.x /= length;
		entranceDirection_.y /= length;
	}

	enemyWt_.scale_ = {0.5f, 0.5f, 0.5f};

	enemyWt_.TransferMatrix();
	enemyWt_.UpdateMatrix();

	// 弾モデル
	bollModel_ = Model::CreateFromOBJ("boll", true);

	// 敵の移動
	moveDirection_.x = 0.0f;
	moveDirection_.y = -1.0f;

	length = sqrtf(moveDirection_.x * moveDirection_.x + moveDirection_.y * moveDirection_.y);

	if (length > 0.0f) {
		moveDirection_.x /= length;
		moveDirection_.y /= length;
	}

	// 初期攻撃は追尾
	SetAttackType(AttackType::Homing);

	// 初期状態は入場
	ChangeState(EnemyStateType::kEntrance);
}

// 状態切り替え
void Enemy::ChangeState(EnemyStateType nextState) {

	// 同じ状態なら切り替えない
	if (currentState_ && stateType_ == nextState) {
		return;
	}

	switch (nextState) {

	case EnemyStateType::kEntrance:
		currentState_ = std::make_unique<EnemyEntranceState>();
		break;

	case EnemyStateType::kActive:
		currentState_ = std::make_unique<EnemyActiveState>();
		break;

	case EnemyStateType::kDead:
		currentState_ = std::make_unique<EnemyDeadState>();
		break;
	}

	stateType_ = nextState;
}

// 攻撃パターンの切り替え
void Enemy::SetAttackType(AttackType type) {

	delete enemyAttack_;
	enemyAttack_ = nullptr;

	switch (type) {

	case AttackType::Homing:
		enemyAttack_ = new HomingAttack();
		break;

	case AttackType::Fan:
		enemyAttack_ = new FanAttack();
		break;

	case AttackType::Rain:
		enemyAttack_ = new RainAttack();
		break;
	}

	if (enemyAttack_ != nullptr) {
		enemyAttack_->Initialize(&enemyWt_, bollModel_, camera_, player_);
	}
}

// 最大発射数の設定
void Enemy::SetMaxShotCount(int count) {

	if (enemyAttack_ != nullptr) {
		enemyAttack_->SetMaxShotCount(count);
	}
}

// 高速発射の設定
void Enemy::SetRapidFire(bool isRapid) {

	if (enemyAttack_ != nullptr) {
		enemyAttack_->SetRapidFire(isRapid);
	}
}

// 入場処理
bool Enemy::UpdateEntrance() {

	bool isFinished = false;

	if (isFirstEnemy_) {

		enemyWt_.translation_.x += speed_;

		if (enemyWt_.translation_.x > -2.0f) {

			speed_ = 0.0f;
			isFinished = true;
		}

	} else {

		enemyWt_.translation_.x += entranceDirection_.x * speed_;

		enemyWt_.translation_.y += entranceDirection_.y * speed_;

		float distance = sqrtf(enemyWt_.translation_.x * enemyWt_.translation_.x + enemyWt_.translation_.y * enemyWt_.translation_.y);

		if (distance < 2.0f) {
			isFinished = true;
		}
	}

	enemyWt_.UpdateMatrix();

	return isFinished;
}

// 敵の移動
void Enemy::Move() {

	swayTime_ += 1.0f / 60.0f;

	enemyWt_.translation_.x += sinf(swayTime_ * 2.0f) * 0.02f;

	enemyWt_.translation_.y += moveDirection_.y * moveSpeed_;
}

// ダメージ
void Enemy::TakeDamage() {

	if (currentState_) {
		ChangeState(currentState_->OnDamage());
	}
}

// プレイヤー弾との当たり判定
void Enemy::CheckCollision(PlayerBullet* playerBullet) {

	Vector3 enemyPosition = enemyWt_.translation_;
	Vector3 bulletPosition = playerBullet->GetPosition();

	float diffX = enemyPosition.x - bulletPosition.x;
	float diffY = enemyPosition.y - bulletPosition.y;
	float diffZ = enemyPosition.z - bulletPosition.z;

	float distance = sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);

	if (distance <= 1.0f) {

		playerBullet->SetDead();

		// 現在は敵の死亡処理を無効化
		// TakeDamage();
	}
}

// 戦闘中の更新
void Enemy::UpdateActive() {

	Move();

	if (enemyAttack_ != nullptr) {
		enemyAttack_->Update();
	}

	enemyWt_.UpdateMatrix();
}

// 更新
void Enemy::Update() {

	if (!currentState_) {
		return;
	}

	ChangeState(currentState_->Update(*this));
}

// 描画
void Enemy::Draw() {

	enemyModel_->Draw(enemyWt_, *camera_);

	if (enemyAttack_ != nullptr) {
		enemyAttack_->DrawBullets();
	}
}