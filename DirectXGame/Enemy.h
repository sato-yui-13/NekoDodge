
#pragma once
#include "EnemyAttack.h"
#include "KamataEngine.h"
#include "PlayerBullet.h"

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

	void Initialize(KamataEngine::Model* enemyModel, KamataEngine::Camera* camera, player* player, KamataEngine::Vector3 position, bool isFirstEnemy);

	// 入場
	void UpdateEntrance();
	bool IsEntranceFinished() const { return isEntranceFinished_; }

	// 更新・描画
	void Move();
	void Update();
	void Draw();

	// 死亡
	bool IsDead() const { return isDead_; }

	void TakeDamage();

	// 当たり判定
	void CheckCollision(PlayerBullet* playerBullet);

	// 現在位置の取得
	KamataEngine::Vector3 GetPosition() const { return enemyWt_.translation_; }

	// 攻撃設定
	void SetMaxShotCount(int count);
	void SetRapidFire(bool isRapid);

private:
	// 攻撃の管理（ポリモーフィズム）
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

	// 入場
	bool isEntranceFinished_ = false;
	float speed_ = 0.05f;
	KamataEngine::Vector2 entranceDirection_;
	bool isFirstEnemy_ = false;

	// 死亡フラグ
	bool isDead_ = false;

	// 自由移動--ふらふら--
	KamataEngine::Vector2 moveDirection_;
	float moveTimer_ = 0.0f;
	float moveSpeed_ = 0.025f;
	float swayTime_ = 0.0f;
};
