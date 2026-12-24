#pragma once

// シーンの種類
enum class SceneType { kTitle, kGame, kOver, kClear };

class Scene {
public:
	virtual ~Scene() = default;

	// 初期化
	virtual void Initialize() = 0;

	// 更新
	virtual void Update() = 0;

	// 描画
	virtual void Draw() = 0;

	// 次のシーンを判断
	virtual SceneType DecideNextScene() = 0;
};