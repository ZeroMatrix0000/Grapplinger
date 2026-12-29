/*
 * FileName:     GamePlaySceneStatePause.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * ゲームプレイシーンのポーズ状態
 */

#include "Pch.h"
#include "GamePlaySceneStatePause.h"

#include "GamePlaySceneStates.h"
#include "../GamePlaySceneInternals.h"
#include "Scripts/GameObjects/UIs/TargetPoint/TargetPoint.h"
#include "Scripts/GameObjects/UIs/SideMenu/SideMenu.h"
#include "Scripts/GameObjects/UIs/SideUI/SideUI.h"
#include "Scripts/GameObjects/UIs/HideAndDisplay/HideAndDisplay.h"
#include "Scripts/Main/GameContext.h"
#include "Scripts/Main/IGameInput.h"
#include "Scripts/Commons/Renderings/Image/Image.h"
#include "Scripts/Commons/Systems/IInput.h"

// コンストラクタ
GamePlaySceneStatePause::GamePlaySceneStatePause()
{
}

// 開始処理
void GamePlaySceneStatePause::Enter(Ref<GamePlaySceneInternals> internalsRef)
{
	// レティクルを非表示
	internalsRef->reticleRef->SetColor(DirectX::Colors::Transparent);
	// ターゲット照準を非表示
	internalsRef->targetPointRef->Hide();
	// ポーズ画面を開く
	internalsRef->pauseScreenRef->Pause(true);

	// マウスをループ解除
	internalsRef->gameContextRef->GetIInput()->SetMousePositionLoop(false);
	internalsRef->gameContextRef->GetIInput()->DisplayCursor(true);
}

// 更新処理
void GamePlaySceneStatePause::Update(Ref<GamePlaySceneInternals> internalsRef, float elapsedTime)
{
	// ゲーム入力
	Ref iGameInput = internalsRef->gameContextRef->GetIGameInput();

	// ポーズ画面を閉じる
	if (iGameInput->GetMenuBack())
	{
		SetNextState(std::make_unique<GamePlaySceneStateField>());
		return;
	}

	// 上選択
	if (iGameInput->GetMenuAbove())
	{
		internalsRef->pauseScreenRef->SelectAbove();
	}
	// 下選択
	if (iGameInput->GetMenuBelow())
	{
		internalsRef->pauseScreenRef->SelectBelow();
	}
	// 決定
	if (iGameInput->GetMenuDecide())
	{
		internalsRef->pauseScreenRef->Decide();
	}

	// ポーズ画面の更新
	internalsRef->pauseScreenRef->Update(elapsedTime);
	internalsRef->pauseScreenRef->UpdateConstantBuffer(elapsedTime);
	// クリア画面の更新
	internalsRef->clearScreenRef->Update(elapsedTime);

	// [Esc]: ポーズの更新
	internalsRef->escToPauseRef->Update(elapsedTime, true);

	// 操作方法の更新
	internalsRef->howToRef->Update(elapsedTime, true);
	internalsRef->howToHeaderRef->Update(elapsedTime, true);

	// ポーズ中でないなら終了
	if (!internalsRef->pauseScreenRef->IsPausing())
	{
		SetNextState(std::make_unique<GamePlaySceneStateField>());
	}
}

// 終了処理
void GamePlaySceneStatePause::Exit(Ref<GamePlaySceneInternals> internalsRef)
{
	// ポーズ画面を閉じる
	internalsRef->pauseScreenRef->Pause(false);

	// マウスをループ
	internalsRef->gameContextRef->GetIInput()->SetMousePositionLoop(true);
	internalsRef->gameContextRef->GetIInput()->DisplayCursor(false);
}
