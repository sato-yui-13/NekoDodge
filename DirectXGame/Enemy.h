#pragma once

#include "EnemyAttack.h"
#include "EnemyState.h"
#include "KamataEngine.h"
#include "PlayerBullet.h"
#include <memory>

class player;

// 攻撃クラスの前方宣言
class HomingAttack;
class FanAttack;
class RainAttack;

class Enemy {
public:
	~Enemy();

	// 攻撃パターン
	enum class AttackType {
		Homing,
		Fan,
		Rain,
	};

	void SetAttackType(AttackType type);

	// 初期化
	void Initialize(KamataEngine::Model* enemyModel, KamataEngine::Camera* camera, player* player, KamataEngine::Vector3 position, bool isFirstEnemy);

	// 更新・描画
	void Update();
	void Draw();

	// 死亡判定
	bool IsDead() const { return stateType_ == EnemyStateType::kDead; }

	// ダメージ
	void TakeDamage();

	// 当たり判定
	void CheckCollision(PlayerBullet* playerBullet);

	// 現在位置の取得
	KamataEngine::Vector3 GetPosition() const { return enemyWt_.translation_; }

	// 攻撃設定
	void SetMaxShotCount(int count);
	void SetRapidFire(bool isRapid);

private:
	// 状態クラスへのアクセス許可
	friend class EnemyEntranceState;
	friend class EnemyActiveState;

	//========== 状態管理 ==========

	std::unique_ptr<EnemyState> currentState_;

	EnemyStateType stateType_ = EnemyStateType::kEntrance;

	void ChangeState(EnemyStateType nextState);

	// 状態ごとの処理
	bool UpdateEntrance();
	void UpdateActive();

	// 移動
	void Move();

	//========== 攻撃管理 ==========

	EnemyAttack* enemyAttack_ = nullptr;

	// カメラ
	KamataEngine::Camera* camera_ = nullptr;

	// プレイヤー
	player* player_ = nullptr;

	// 敵のモデル
	KamataEngine::Model* enemyModel_ = nullptr;
	KamataEngine::Model* bollModel_ = nullptr;

	// 敵の位置
	KamataEngine::WorldTransform enemyWt_;

	//========== 入場 ==========

	float speed_ = 0.05f;
	KamataEngine::Vector2 entranceDirection_;
	bool isFirstEnemy_ = false;

	//========== 自由移動 ==========

	KamataEngine::Vector2 moveDirection_;
	float moveTimer_ = 0.0f;
	float moveSpeed_ = 0.025f;
	float swayTime_ = 0.0f;
};