#pragma once
#include "KamataEngine.h"
#include "title.h"
#include "changeScene.h"
#include "BackScreen.h"
#include "Scene.h"

// ゲームシーン
class TitleScene : public Scene {
public:
	TitleScene();
	~TitleScene() override;
	
	void Initialize() override;
	void Update() override;
	void Draw() override;

	// 終わりの判定
	bool IsAnimEnd() const { return changeScene_->IsAnimEnd(); }
	
	// 次のシーンを判断
	SceneType DecideNextScene() override;

private:
	
	//  カメラ
	KamataEngine::Camera* camera_ = nullptr;

	//文字と背景
	Title* title_ = nullptr;
	// 背景の動き
	BackScreen* backScreen_ = nullptr;
	
	//シーン切り替えアニメーション
	changeScene* changeScene_ = nullptr;



	KamataEngine::Model* titleModel_;
	KamataEngine::Model* spaceModel_;
	KamataEngine::Model* screenModel_;

	KamataEngine::Model* colorfulModel_[100];

	

	KamataEngine::Model* flourModel_[10];

	

	
};