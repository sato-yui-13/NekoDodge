
#pragma once

#include "GameClear.h"
#include "GameOver.h"
#include "GameScene.h"
#include "KamataEngine.h"
#include "Scene.h"
#include "TitleScene.h"

// シーンの種類
enum class SceneType { kTitle, kGame, kOver, kClear };

class GameManager {
public:
	GameManager();
	~GameManager();

	// 初期化
	void Initialize();

	// シーン切り替え
	void ChangeScene();

	// 更新
	void Update();

	// 描画
	void Draw();

private:
	// 現在のシーン（基底クラスのポインタ）
	Scene* currentScene_ = nullptr;

	// シーンの種類
	SceneType scene_ = SceneType::kTitle;
	SceneType oldScene_ = SceneType::kGame;

	// カメラ
	KamataEngine::Camera camera_;

	// ゲーム時間
	float gameTimer_ = 0.0f;

	// クリア演出
	float clearTimer_ = 0.0f;
	bool isClearEffect_ = false;

	// 白いフェード
	uint32_t whiteTextureHandle_ = 0;
	KamataEngine::Sprite* whiteSprite_ = nullptr;
};
