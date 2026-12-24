
#pragma once
#include "Collision.h"
#include "Enemy.h"
#include "KamataEngine.h"
#include "Particle.h"
#include "player.h"
#include "title.h"
#include "Scene.h"
#include <vector>

// ゲームシーン
class GameScene : public Scene {
public:
	// コンストラクタ
	GameScene();

	// デストラクタ
	~GameScene() override;

	// 初期化
	void Initialize() override;

	// プレイヤー死亡判定
	bool IsPlayerDead() const;

	// 演出終了判定
	bool IsExplosionFinished() const;

	SceneType DecideNextScene() override;

	// 更新
	void Update() override;

	// 描画
	void Draw() override;

private:
	// 敵生成
	void CreateEnemy();

	//========= player ===========
	player* player_ = nullptr;
	KamataEngine::Model* playerModel_ = nullptr;
	bool isPlayerDead_ = false;

	//=========== 敵 ==============
	std::vector<Enemy*> enemies_;
	KamataEngine::Model* enemyModel_ = nullptr;
	bool isEnemyEntranceStarted_ = false;

	// 攻撃パターンのカウント
	int enemySpawnCount_ = 0;

	// 何体出ているか
	int enemiesPerWave_ = 1;

	//========== パーティクル ============
	std::vector<Particle*> particles_;
	KamataEngine::Model* particleModel_ = nullptr;

	//========= 背景 ===========
	KamataEngine::Model* backgroundModel_ = nullptr;
	KamataEngine::WorldTransform backgroundTransform_;

	//========= カメラ ===========
	KamataEngine::Camera* camera_ = nullptr;

	// ゲーム時間
	float gameTimer_ = 0.0f;

	// クリア演出の設定
	static constexpr float kClearStartTime = 40.0f;
	static constexpr float kClearFadeDuration = 1.0f;

	// クリア演出
	float clearTimer_ = 0.0f;
	KamataEngine::Sprite* whiteSprite_ = nullptr;


	//***********  種  ************
	//==== 出現 ===
	//最大個数
	int maxEnemyCount_ = 10;
	//次の出現時間
	float spawnTimer_ = 0.0f;
	//出現感覚
	float spawnInterval_ = 3.0f;
	

};
