#pragma once
#include "Scene.h"
#include <memory>

class GameManager {
public:
	void Initialize();
	void Update();
	void Draw();

private:
	// シーン切り替え
	void ChangeScene(SceneType nextScene);

	// 現在のシーン
	std::unique_ptr<Scene> currentScene_;

	// 現在のシーンの種類
	SceneType scene_ = SceneType::kTitle;
};