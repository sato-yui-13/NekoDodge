#include "GameManager.h"
#include "GameClear.h"
#include "GameOver.h"
#include "GameScene.h"
#include "TitleScene.h"

void GameManager::Initialize() { ChangeScene(SceneType::kTitle); }

void GameManager::ChangeScene(SceneType nextScene) {

	// 同じシーンなら切り替えない
	if (currentScene_ && scene_ == nextScene) {
		return;
	}

	// 次のシーンを生成
	switch (nextScene) {
	case SceneType::kTitle:
		currentScene_ = std::make_unique<TitleScene>();
		break;

	case SceneType::kGame:
		currentScene_ = std::make_unique<GameScene>();
		break;

	case SceneType::kOver:
		currentScene_ = std::make_unique<GameOver>();
		break;

	case SceneType::kClear:
		currentScene_ = std::make_unique<GameClear>();
		break;
	}

	// 初期化
	currentScene_->Initialize();

	scene_ = nextScene;
}

void GameManager::Update() {

	if (!currentScene_) {
		return;
	}

	currentScene_->Update();

	// 現在のシーンに遷移先を聞く
	ChangeScene(currentScene_->DecideNextScene());
}

void GameManager::Draw() {

	if (currentScene_) {
		currentScene_->Draw();
	}
}