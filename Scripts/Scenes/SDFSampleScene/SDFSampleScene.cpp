/*
 * FileName:     SDFSampleScene.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/17
 *
 * サンプルシーン
 */

#include "Pch.h"
#include "SDFSampleScene.h"

#include "Scripts/GameObjects/Objects/DebugCamera/DebugCamera.h"
#include "Scripts/Main/GameContext.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/Systems/IWindowController.h"
#include "Scripts/Commons/Systems/IInput.h"
#include "Scripts/Commons/Scenes/ISceneManager.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/GameObjects/IGameObjectManager.h"
#include "Scripts/Commons/Renderings/Canvas.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"
#include "Scripts/Commons/Renderings/Particle/ParticleSample.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Colliders/SphereCollider.h"
#include "Scripts/Commons/Colliders/MeshCollider.h"

 // コンストラクタ
SDFSampleScene::SDFSampleScene(const ComponentDesc& desc, Ref<const GameContext> context)
	: Scene{ desc, context }
	, m_canvasRef{ GetOwner()->GetNullComponent<Renderings::Canvas>() }
{
}

// 初期化処理
void SDFSampleScene::Initialize()
{
	// コンテキスト
	Ref gameContext = GetContext();

	// 出力サイズ
	const Math::Vector2& outputSize = gameContext->GetIWindowController()->GetOutputSize();

	// ゲームオブジェクト管理
	Ref iGameObjectManager = gameContext->GetIGameObjectManager();

	iGameObjectManager->SetGameObjectsRef(GetGameObjects());
	iGameObjectManager->Load("Scene_SDFSample");

	// キャンバスを取得
	m_canvasRef = iGameObjectManager->Find("Canvas")->GetComponent<Renderings::Canvas>();
	m_canvasRef->SetSize(outputSize);
}

// 更新処理
void SDFSampleScene::Update(float elapsedTime)
{
	// 入力管理
	Ref iInput = GetContext()->GetIInput();

	// F5でシーン移動
	if (iInput->GetKeyDown(KeyName::F5))
	{
		GetContext()->GetISceneManager()->SetNextScene<SDFSampleScene>();
		return;
	}
}

// 終了処理
void SDFSampleScene::Finalize()
{
}

// メッセージを受け取る
void SDFSampleScene::AcceptMessage(const std::string& message, const std::any& value)
{
	if (message == "WindowSizeChanged")
	{
		// 出力サイズ
		const Math::Vector2& outputSize = std::any_cast<const Math::Vector2&>(value);
		// キャンバスのサイズを設定
		m_canvasRef->SetSize(outputSize);
	}
}
