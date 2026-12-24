#pragma once
#include "KamataEngine.h"
#include "Scene.h"
// ゲームシーン
class GameClear : public Scene {
public:
	GameClear();
	~GameClear() override;

	// 初期化
	void Initialize() override;

	SceneType DecideNextScene() override;
	// 更新
	void Update() override;

	// 描画
	void Draw() override;

private:
	// 背景
	KamataEngine::Sprite* sprite_ = nullptr;

	// 背景
	uint32_t textureHandle_ = 0;
};