#include "GameClear.h"
#include <Windows.h>

using namespace KamataEngine;
GameClear::GameClear() {}

GameClear::~GameClear() { delete sprite_; }

void GameClear::Initialize() {
	// 背景
	textureHandle_ = TextureManager::Load("clear/GameClear.png");
	sprite_ = Sprite::Create(textureHandle_, {0, 0});
}

SceneType GameClear::DecideNextScene() {

	if (Input::GetInstance()->TriggerKey(DIK_SPACE)) {
		return SceneType::kTitle;
	}

	return SceneType::kClear;
}

void GameClear::Update() {}

void GameClear::Draw() {
	Sprite::PreDraw();
	sprite_->Draw();
	Sprite::PostDraw();
}
