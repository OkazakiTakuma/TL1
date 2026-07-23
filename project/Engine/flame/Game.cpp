#include "Game.h"
#include "ImGuiManager.h"
#include "Input.h"
#include "Object3dCommon.h"
#include "ParticleManager.h"
#include "PostEffect.h"
#include "SkyBoxCommon.h"
#include "SpriteCommon.h"

/// <summary>
/// 必要なリソースを準備し、オブジェクトを初期化します。
/// </summary>
void Game::Initialize() {

	FlameWork::Initialize();
	camera = std::make_unique<Camera>();
	camera->SetTranslate({ 0.0f, 0.0f, -20.0f });
	Object3dCommon::GetInstance()->SetDefaultCamera(camera.get());

	ParticleManager::GetInstance()->SetCamera(camera.get());
	SkyBoxCommon::GetInstance()->SetDefaultCamera(camera.get());
}

/// <summary>
/// 毎フレームの状態更新を行います。
/// </summary>
void Game::Update() {
	ImGuiManager::GetInstance()->Begin();
	// ============================

	FlameWork::Update();
	if (FlameWork::IsEndRequest()) {
		return;
	}
	if (ImGuiManager::GetInstance()->UpdateHotReload({}, {})) {
		endRequest = true;
		return;
	}
	Input::GetInstance()->Update();

	if (Input::GetInstance()->TriggerKey(DIK_F11)) {
		ToggleFullscreen();
	}
	if (camera) {
		camera->SetAspectRatio(GetRenderAspectRatio());
		camera->Update();
	}
	PostEffect::GetInstance()->UpdateHotkeys();

	if (Input::GetInstance()->TriggerKey(DIK_ESCAPE)) {
		endRequest = true;
	}
}

/// <summary>
/// 現在の状態をもとに描画処理を行います。
/// </summary>
void Game::Draw() {
	SpriteCommon::GetInstance()->GetDxCommon()->PreDraw();
	PostEffect::GetInstance()->DrawImGui();
	ImGuiManager::GetInstance()->End();
	ImGuiManager::GetInstance()->Draw();

	SpriteCommon::GetInstance()->GetDxCommon()->PostDraw();
}

/// <summary>
/// 確保したリソースを解放し、終了処理を行います。
/// </summary>
void Game::Finalize() {
	camera.reset();
	FlameWork::Finalize();
}
