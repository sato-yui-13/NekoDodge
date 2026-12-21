
#include "GameManager.h"
#include <Windows.h>

using namespace KamataEngine;

GameManager::GameManager() {}

GameManager::~GameManager() {

	// 現在のシーンを解放
	delete currentScene_;
	currentScene_ = nullptr;

	delete whiteSprite_;
	whiteSprite_ = nullptr;
}

// 初期化
void GameManager::Initialize() {

	// 白くなるスプライト
	whiteTextureHandle_ = TextureManager::Load("white1x1.png");
	whiteSprite_ = Sprite::Create(whiteTextureHandle_, {0, 0});
	whiteSprite_->SetSize({1280.0f, 720.0f});

	// カメラ
	camera_.Initialize();
	camera_.translation_ = {0, 0, -20};
	camera_.rotation_.x = 0.2f;
	camera_.UpdateMatrix();

	// 最初のシーン
	ChangeScene();
}

// シーン切り替え
void GameManager::ChangeScene() {

	if (scene_ == oldScene_) {
		return;
	}

	// 前のシーンを解放
	delete currentScene_;
	currentScene_ = nullptr;

	switch (scene_) {

	case SceneType::kTitle:

		camera_.Initialize();
		camera_.translation_ = {0, 40, -20};
		camera_.rotation_.x = 0.2f;
		camera_.UpdateMatrix();

		currentScene_ = new TitleScene();
		currentScene_->Initialize();

		break;

	case SceneType::kGame:

		currentScene_ = new GameScene();
		currentScene_->Initialize();

		gameTimer_ = 0.0f;
		clearTimer_ = 0.0f;
		isClearEffect_ = false;

		break;

	case SceneType::kOver:

		currentScene_ = new GameOver();
		currentScene_->Initialize();

		break;

	case SceneType::kClear:

		currentScene_ = new GameClear();
		currentScene_->Initialize();

		break;
	}

	oldScene_ = scene_;
}

// 更新
void GameManager::Update() {

	if (currentScene_ == nullptr) {
		return;
	}

	// 基底クラスのポインタ経由で更新
	currentScene_->Update();

	switch (scene_) {

	case SceneType::kTitle: {

		TitleScene* titleScene = dynamic_cast<TitleScene*>(currentScene_);

		if (titleScene != nullptr && titleScene->IsAnimEnd()) {
			scene_ = SceneType::kGame;
			ChangeScene();
			return;
		}

		break;
	}

	case SceneType::kGame: {

		gameTimer_ += 1.0f / 60.0f;

		// 40秒経過したらクリア演出開始
		if (gameTimer_ >= 40.0f && !isClearEffect_) {
			isClearEffect_ = true;
		}

		if (isClearEffect_) {
			clearTimer_ += 1.0f / 60.0f;
		}

		// クリア演出終了
		if (clearTimer_ >= 1.0f) {
			scene_ = SceneType::kClear;
			ChangeScene();
			return;
		}

		// プレイヤー死亡演出終了
		GameScene* gameScene = dynamic_cast<GameScene*>(currentScene_);

		if (gameScene != nullptr && gameScene->IsExplosionFinished()) {
			scene_ = SceneType::kOver;
			ChangeScene();
			return;
		}

		break;
	}

	case SceneType::kOver: {

		GameOver* gameOver = dynamic_cast<GameOver*>(currentScene_);

		if (gameOver != nullptr) {

			int selection = gameOver->ConfirmSelection();

			if (selection == 0) {
				// リスタート
				scene_ = SceneType::kGame;
				ChangeScene();
				return;

			} else if (selection == 1) {
				// タイトルへ
				scene_ = SceneType::kTitle;
				ChangeScene();
				return;
			}
		}

		break;
	}

	case SceneType::kClear:

		// SPACEキーでタイトルへ
		if (Input::GetInstance()->TriggerKey(DIK_SPACE)) {
			scene_ = SceneType::kTitle;
			ChangeScene();
		}

		break;
	}
}

// 描画
void GameManager::Draw() {

	if (currentScene_ == nullptr) {
		return;
	}

	// 基底クラスのポインタ経由で描画
	currentScene_->Draw();

	// 白いフェード
	if (scene_ == SceneType::kGame && isClearEffect_) {

		whiteSprite_->SetColor({1.0f, 1.0f, 1.0f, clearTimer_});

		Sprite::PreDraw();
		whiteSprite_->Draw();
		Sprite::PostDraw();
	}
}
