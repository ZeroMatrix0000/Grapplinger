/*
 * FileName:     GamePlaySceneStateField.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * ゲームプレイシーンのフィールド状態
 */

#include "Pch.h"
#include "GamePlaySceneStateField.h"

#include "../GamePlaySceneInternals.h"
#include "GamePlaySceneStates.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/GameObjects/Objects/Player/Player.h"
#include "Scripts/GameObjects/Objects/Player/PlayerCamera.h"
#include "Scripts/GameObjects/Objects/Player/States/PlayerStates.h"
#include "Scripts/GameObjects/Objects/NPC/NPCManager.h"
#include "Scripts/GameObjects/Objects/Slime/SlimeManager.h"
#include "Scripts/GameObjects/Objects/CheckPoint/CheckPointManager.h"
#include "Scripts/GameObjects/Objects/Goal/Goal.h"
#include "Scripts/GameObjects/Objects/Coin/CoinManager.h"
#include "Scripts/GameObjects/Objects/Shadow/ShadowManager.h"
#include "Scripts/GameObjects/UIs/Z2Talk/Z2Talk.h"
#include "Scripts/GameObjects/UIs/BlackBelt/BlackBelt.h"
#include "Scripts/GameObjects/UIs/MessageWindow/MessageWindow.h"
#include "Scripts/GameObjects/UIs/TargetPoint/TargetPoint.h"
#include "Scripts/GameObjects/UIs/SideMenu/SideMenu.h"
#include "Scripts/GameObjects/UIs/SideUI/SideUI.h"
#include "Scripts/GameObjects/UIs/HideAndDisplay/HideAndDisplay.h"
#include "Scripts/Main/GameContext.h"
#include "Scripts/Main/IGameInput.h"
#include "Scripts/Commons/Colliders/MeshCollider.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Renderings/Model3D/Model3D.h"
#include "Scripts/Commons/Renderings/Model3D/Model3DSource.h"
#include "Scripts/Commons/Renderings/Image/Image.h"
#include "Scripts/Commons/Renderings/Shader/PixelShader.h"
#include "Scripts/Commons/Scenes/ISceneManager.h"
#include "Scripts/Commons/Systems/IFlagManager.h"

// コンストラクタ
GamePlaySceneStateField::GamePlaySceneStateField()
	: m_retryTimer{}
{
}

// 開始処理
void GamePlaySceneStateField::Enter(Ref<GamePlaySceneInternals> internalsRef)
{
	m_retryTimer.Initialize(0.75f, 0.0f, 0.75f);

	// レティクルを表示
	internalsRef->reticleRef->SetColor(DirectX::Colors::White);
}

// 更新処理
void GamePlaySceneStateField::Update(Ref<GamePlaySceneInternals> internalsRef, float elapsedTime)
{
	// プレイヤーがフリーズ状態なら何もしない
	if (internalsRef->playerRef->IsState<PlayerStateFreeze>())
	{
		internalsRef->playerRef->Update(elapsedTime, Math::Vector3::Zero, false, false);

		// カメラの更新
		internalsRef->playerCameraRef->SetTarget(internalsRef->playerRef->GetCameraTarget());
		internalsRef->playerCameraRef->Rotate(Math::Vector2::Zero);
		internalsRef->playerCameraRef->MeshCorrect(internalsRef->groundMeshRef->GetWorldMesh(), internalsRef->playerRef->GetPosition());
		internalsRef->playerCameraRef->Update(elapsedTime);
		internalsRef->iCameraScreenRef->UpdateViewMatrix();
		return;
	}

	// ゲーム入力
	Ref iGameInput = internalsRef->gameContextRef->GetIGameInput();

	// 敗北状態
	if (internalsRef->playerRef->IsState<PlayerStateDefeat>())
	{
		// 入力を無効化
		if (iGameInput->GetIsActive())
		{
			iGameInput->SetActive(false);

			// プレイヤーの丸影の半径を 0 に
			Ref constantBufferRef = internalsRef->groundModelRef->GetModelSource()->GetPixelShader()->GetConstantBufferRef();
			constantBufferRef->SetVariable("ShadowRadius", 0.0f);

			// カメラを固定
			internalsRef->playerCameraRef->FixEyePosition();
		}

		m_retryTimer -= elapsedTime;
		if (!internalsRef->gameContextRef->GetISceneManager()->IsChanging() && m_retryTimer.IsMin())
		{
			internalsRef->gameContextRef->GetISceneManager()->SetNextScene<GamePlayScene>();
		}
	}

	// ポーズ画面を開く
	if (iGameInput->GetPause())
	{
		SetNextState(std::make_unique<GamePlaySceneStatePause>());
		return;
	}

	// 糸伸ばし入力で糸を伸ばす
	if (iGameInput->GetPlayerExpandWire() && internalsRef->playerRef->CanExpandWire())
	{
		TargetPoint::Info info = internalsRef->targetPointRef->GetTargetInfo();
		internalsRef->playerRef->ExpandWire(info.position, static_cast<PlayerInternals::TargetType>(info.type));
	}

	// NPCの更新
	internalsRef->nPCManagerRef->SetRotation(internalsRef->playerRef->GetPosition());
	internalsRef->nPCManagerRef->Update(elapsedTime);
	internalsRef->nPCManagerRef->SetCursor(internalsRef->iCameraScreenRef.Const());

	// スライムの更新
	internalsRef->slimeManagerRef->Update(elapsedTime);

	// ゴールの更新
	internalsRef->goalRef->Update(elapsedTime);

	// コイン管理の更新
	internalsRef->coinManagerRef->Update(elapsedTime);

	// プレイヤーの更新
	internalsRef->playerRef->Update(elapsedTime, iGameInput->GetPlayerMove(), iGameInput->GetPlayerDash(), iGameInput->GetPlayerJump());
	internalsRef->nPCManagerRef->PlayerCollide(internalsRef->playerRef);
	internalsRef->playerRef->MeshCorrect(internalsRef->groundMeshRef->GetWorldMesh());
	internalsRef->playerRef->UpdateModel(elapsedTime);
	internalsRef->playerRef->DeathFloorCheck(internalsRef->deathFloorRef->GetWorldBox());
	internalsRef->slimeManagerRef->PlayerCollide(internalsRef->playerRef);
	internalsRef->goalRef->PlayerCollide(internalsRef->playerRef);
	internalsRef->coinManagerRef->PlayerCollide(internalsRef->playerRef->GetBox(), internalsRef->playerRef->GetWireLine());

	// チェックポイントの更新
	{
		Ref checkPointNum = internalsRef->gameContextRef->GetIFlagManager()->GetFlagRef<int>("CheckPointNumber");
		int newNum = internalsRef->checkPointManagerRef->Check(internalsRef->playerRef->GetBox());
		if (checkPointNum.GetValue() < newNum)
		{
			checkPointNum.GetValue() = newNum;
		}
	}

	// ゴールの HP が 0 なら クリアシーンに移動
	if (internalsRef->goalRef->GetHp() == 0)
	{
		SetNextState(std::make_unique<GamePlaySceneStateClear>());
	}

	// 影情報の更新
	internalsRef->shadowManagerRef->UpdateConstantBuffer
	(
		internalsRef->groundModelRef->GetModelSource()->GetPixelShader()->GetConstantBufferRef()
	);

	// カメラの更新
	internalsRef->playerCameraRef->SetTarget(internalsRef->playerRef->GetCameraTarget());
	internalsRef->playerCameraRef->Rotate(iGameInput->GetPlayerCameraRotate());
	internalsRef->playerCameraRef->MeshCorrect(internalsRef->groundMeshRef->GetWorldMesh(), internalsRef->playerRef->GetPosition());
	internalsRef->playerCameraRef->Update(elapsedTime);
	internalsRef->iCameraScreenRef->UpdateViewMatrix();

	// プレイヤーが話せる状態か
	bool canSpeak = internalsRef->playerRef->IsState<PlayerStateOnGround>();

	// 糸伸ばし中ならカーソルを非表示
	internalsRef->nPCManagerRef->HideCursor(!canSpeak);

	// はなすの更新
	internalsRef->z2TalkRef->SetPosition(internalsRef->playerRef->GetBox(), internalsRef->iCameraScreenRef.Const());
	internalsRef->z2TalkRef->Update(elapsedTime, internalsRef->nPCManagerRef->GetPFocusedNPC() != nullptr && canSpeak);

	// 上下の黒帯の更新
	internalsRef->blackBeltRef->Update(elapsedTime);

	// 話しかけられるNPC
	const NPC* pFocusedNPC = internalsRef->nPCManagerRef->GetPFocusedNPC();
	// NPCに話しかけられる状態かつ
	// プレイヤーが話せる状態かつ
	// インタラクト入力がされたならイベント状態へ
	if (pFocusedNPC && canSpeak && iGameInput->GetFieldInteract())
	{
		SetNextState(std::make_unique<GamePlaySceneStateEvent>());
	}

	// メッセージウィンドウの更新
	internalsRef->messageWindowRef->Update(elapsedTime);

	// ターゲットの更新
	if (internalsRef->playerRef->CanExpandWire())
	{
		internalsRef->targetPointRef->Update(elapsedTime);
	}
	else
	{
		internalsRef->targetPointRef->Hide();
	}

	// ポーズ画面の更新
	internalsRef->pauseScreenRef->Update(elapsedTime);
	internalsRef->pauseScreenRef->UpdateConstantBuffer(elapsedTime);
	// クリア画面の更新
	internalsRef->clearScreenRef->Update(elapsedTime);

	// [Esc]: ポーズの更新
	internalsRef->escToPauseRef->Update
	(
		elapsedTime,
		internalsRef->playerRef->GetMoveVelocity().LengthSquared() > Math::EPSILON ||
		!internalsRef->playerRef->IsState<PlayerStateOnGround>() &&
		!internalsRef->playerRef->IsState<PlayerStateStick>()
	);

	// 操作方法の更新
	internalsRef->howToRef->Update(elapsedTime, false);
	internalsRef->howToHeaderRef->Update(elapsedTime, false);

	// 背景の更新
	internalsRef->backGroundRef->GetPixelShader()->GetConstantBufferRef()->SetVariable
	(
		"Quaternion",
		internalsRef->playerCameraRef->GetRotation().CreateQuaternion()
	);
}

// 終了処理
void GamePlaySceneStateField::Exit(Ref<GamePlaySceneInternals> internalsRef)
{
}
