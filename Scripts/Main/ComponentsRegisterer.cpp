/*
 * FileName:     ComponentsRegisterer.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * コンポーネント登録者
 */

#include "Pch.h"
#include "ComponentsRegisterer.h"

#include "IsDerivedRegister.h"
#include "../GameObjects/Objects/DebugCamera/DebugCamera.h"
#include "../GameObjects/Objects/Player/Player.h"
#include "../GameObjects/Objects/Player/PlayerModel.h"
#include "../GameObjects/Objects/Player/PlayerWire.h"
#include "../GameObjects/Objects/Player/PlayerCamera.h"
#include "../GameObjects/Objects/NPC/NPC.h"
#include "../GameObjects/Objects/NPC/NPCManager.h"
#include "../GameObjects/Objects/Slime/Slime.h"
#include "../GameObjects/Objects/Slime/SlimeModel.h"
#include "../GameObjects/Objects/Slime/SlimeManager.h"
#include "../GameObjects/Objects/CheckPoint/CheckPoint.h"
#include "../GameObjects/Objects/CheckPoint/CheckPointManager.h"
#include "../GameObjects/Objects/Goal/Goal.h"
#include "../GameObjects/Objects/Coin/Coin.h"
#include "../GameObjects/Objects/Coin/CoinManager.h"
#include "../GameObjects/Objects/Shadow/ShadowManager.h"
#include "../GameObjects/UIs/SelectMenu/SelectMenu.h"
#include "../GameObjects/UIs/InteractCursor/InteractCursor.h"
#include "../GameObjects/UIs/Z2Talk/Z2Talk.h"
#include "../GameObjects/UIs/BlackBelt/BlackBelt.h"
#include "../GameObjects/UIs/MessageWindow/MessageWindow.h"
#include "../GameObjects/UIs/TargetPoint/TargetPoint.h"
#include "../GameObjects/UIs/SideMenu/SideMenu.h"
#include "../GameObjects/UIs/HideAndDisplay/HideAndDisplay.h"
#include "../GameObjects/UIs/SideUI/SideUI.h"
#include "../Scenes/Scenes.h"
#include "../Scenes/GamePlayScene/Actions/Actions.h"
#include "../Scenes/GamePlayScene/Actions/ActionManager.h"
#include "../Commons/Components/Transform.h"
#include "../Commons/Components/RectTransform.h"
#include "../Commons/Components/ComponentManager.h"
#include "../Commons/GameObjects/GameObjectManager.h"
#include "../Commons/Colliders/BoxCollider.h"
#include "../Commons/Colliders/SphereCollider.h"
#include "../Commons/Colliders/MeshCollider.h"
#include "../Commons/Renderings/Model3D/Model3D.h"
#include "../Commons/Renderings/Model3D/IModel3DRenderer.h"
#include "../Commons/Renderings/Image/Image.h"
#include "../Commons/Renderings/Image/IImageRenderer.h"
#include "../Commons/Renderings/Text/Text.h"
#include "../Commons/Renderings/Text/ITextRenderer.h"
#include "../Commons/Renderings/TextMesh/TextMesh.h"
#include "../Commons/Renderings/Particle/ParticleManager.h"
#include "../Commons/Renderings/CameraScreen.h"
#include "../Commons/Renderings/Canvas.h"
#include "../Commons/Systems/IResources.h"

#define REGISTER(T, U) \
componentManager->RegisterCreate<T>([](const ComponentDesc& desc) { return std::make_unique<T>(desc); }); \
gameObjectManager->Register<T>(U)
#define REGISTER_GAMEOBJECT_MANAGER_ONLY(T, U) \
gameObjectManager->Register<T>(U)

// コンポーネント登録
void ComponentsRegisterer::RegisterComponents
(
	Ref<ComponentManager>              componentManager,
	Ref<GameObjectManager>             gameObjectManager,
	Ref<Renderings::IModel3DRenderer>  iModelRenderer,
	Ref<Renderings::IImageRenderer>    iImageRenderer,
	Ref<Renderings::ITextRenderer>     iTextRenderer,
	Ref<Renderings::ITextMeshRenderer> iTextMeshRenderer,
	Ref<Renderings::IColliderRenderer> iColliderRenderer,
	Ref<Systems::IResources>           iResources,
	Ref<Systems::IFlagManager>         iFlagManager,
	Ref<const GameContext>             context
)
{
	// 長方形の当たり判定
	componentManager->RegisterCreate<Colliders::BoxCollider>([iColliderRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Colliders::BoxCollider>(desc, iColliderRenderer);
		});
	// 球の当たり判定
	componentManager->RegisterCreate<Colliders::SphereCollider>([iColliderRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Colliders::SphereCollider>(desc, iColliderRenderer);
		});
	// メッシュの当たり判定
	componentManager->RegisterCreate<Colliders::MeshCollider>([iColliderRenderer, iResources](const ComponentDesc& desc)
		{
			return std::make_unique<Colliders::MeshCollider>(desc, iColliderRenderer, iResources);
		});
	// 3Dモデル
	componentManager->RegisterCreate<Renderings::Model3D>([iResources](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::Model3D>(desc, iResources);
		});
	// 画像
	componentManager->RegisterCreate<Renderings::Image>([iImageRenderer, iResources](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::Image>(desc, iImageRenderer, iResources);
		});
	// テキスト
	componentManager->RegisterCreate<Renderings::Text>([iTextRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::Text>(desc, iTextRenderer);
		});
	// テキストメッシュ
	componentManager->RegisterCreate<Renderings::TextMesh>([iTextMeshRenderer, iResources](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::TextMesh>(desc, iTextMeshRenderer, iResources);
		});
	// パーティクル管理
	componentManager->RegisterCreate<Renderings::ParticleManager>([iResources](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::ParticleManager>(desc, iResources);
		});
	// カメラ
	componentManager->RegisterCreate<Renderings::ICameraScreen>([iModelRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::CameraScreen<Camera::QuaternionCamera>>(desc, iModelRenderer);
		});
	componentManager->RegisterCreate<Renderings::CameraScreen<Camera::QuaternionCamera>>([iModelRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::CameraScreen<Camera::QuaternionCamera>>(desc, iModelRenderer);
		});
	componentManager->RegisterCreate<Renderings::CameraScreen<Camera::QuaternionTargetCamera>>([iModelRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::CameraScreen<Camera::QuaternionTargetCamera>>(desc, iModelRenderer);
		});
	componentManager->RegisterCreate<Renderings::CameraScreen<Camera::EulerCamera>>([iModelRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::CameraScreen<Camera::EulerCamera>>(desc, iModelRenderer);
		});
	componentManager->RegisterCreate<Renderings::CameraScreen<Camera::EulerTargetCamera>>([iModelRenderer](const ComponentDesc& desc)
		{
			return std::make_unique<Renderings::CameraScreen<Camera::EulerTargetCamera>>(desc, iModelRenderer);
		});
	// サンプルシーン
	componentManager->RegisterCreate<SampleScene>([context](const ComponentDesc& desc)
		{
			return std::make_unique<SampleScene>(desc, context);
		});
	// タイトルシーン
	componentManager->RegisterCreate<TitleScene>([context](const ComponentDesc& desc)
		{
			return std::make_unique<TitleScene>(desc, context);
		});
	// ゲームプレイシーン
	componentManager->RegisterCreate<GamePlayScene>([context](const ComponentDesc& desc)
		{
			return std::make_unique<GamePlayScene>(desc, context);
		});
	// SDFサンプルシーン
	componentManager->RegisterCreate<SDFSampleScene>([context](const ComponentDesc& desc)
		{
			return std::make_unique<SDFSampleScene>(desc, context);
		});
	// アクション管理
	componentManager->RegisterCreate<ActionManager>([iResources](const ComponentDesc& desc)
		{
			return std::make_unique<ActionManager>(desc, iResources);
		});
	componentManager->RegisterCreate<ActionEventBranch>([iFlagManager](const ComponentDesc& desc)
		{
			return std::make_unique<ActionEventBranch>(desc, iFlagManager);
		});
	componentManager->RegisterCreate<ActionSetFlag>([iFlagManager](const ComponentDesc& desc)
		{
			return std::make_unique<ActionSetFlag>(desc, iFlagManager);
		});

	// トランスフォーム
	REGISTER(Transform, "Transform");
	// 2D用トランスフォーム
	REGISTER(RectTransform, "RectTransform");
	// 当たり判定
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Colliders::BoxCollider, "BoxCollider");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Colliders::SphereCollider, "SphereCollider");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Colliders::MeshCollider, "MeshCollider");
	// 3Dモデル
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::Model3D, "Model3D");
	// 画像
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::Image, "Image");
	// 文字
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::Text, "Text");
	// 文字
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::TextMesh, "TextMesh");
	// 文字
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::ParticleManager, "ParticleManager");
	// カメラ画面
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::CameraScreen<Camera::QuaternionCamera>, "QuaternionCameraScreen");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::CameraScreen<Camera::QuaternionTargetCamera>, "QuaternionTargetCameraScreen");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::CameraScreen<Camera::EulerCamera>, "EulerCameraScreen");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(Renderings::CameraScreen<Camera::EulerTargetCamera>, "EulerTargetCameraScreen");
	// キャンバス
	REGISTER(Renderings::Canvas, "Canvas");
	// シーン
	REGISTER_GAMEOBJECT_MANAGER_ONLY(SampleScene, "SampleScene");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(TitleScene, "TitleScene");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(GamePlayScene, "GamePlayScene");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(SDFSampleScene, "SDFSampleScene");
	// アクション
	REGISTER(Action, "Action");
	REGISTER(ActionOpenMessageWindow, "ActionOpenMessageWindow");
	REGISTER(ActionCloseMessageWindow, "ActionCloseMessageWindow");
	REGISTER(ActionSetMessageWindowText, "ActionSetMessageWindowText");
	REGISTER(ActionBeginEasingCamera, "ActionBeginEasingCamera");
	REGISTER(ActionEndEasingCamera, "ActionEndEasingCamera");
	REGISTER(ActionWaitUntilEasingCamera, "ActionWaitUntilEasingCamera");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(ActionEventBranch, "ActionEventBranch");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(ActionSetFlag, "ActionSetFlag");
	REGISTER_GAMEOBJECT_MANAGER_ONLY(ActionManager, "ActionManager");
	// デバッグ用カメラ
	REGISTER(DebugCamera, "DebugCamera");
	// プレイヤー
	REGISTER(Player, "Player");
	REGISTER(PlayerModel, "PlayerModel");
	REGISTER(PlayerWire, "PlayerWire");
	REGISTER(PlayerCamera, "PlayerCamera");
	// NPC管理
	REGISTER(NPC, "NPC");
	REGISTER(NPCManager, "NPCManager");
	// スライム
	REGISTER(Slime, "Slime");
	REGISTER(SlimeModel, "SlimeModel");
	REGISTER(SlimeManager, "SlimeManager");
	// チェックポイント
	REGISTER(CheckPoint, "CheckPoint");
	REGISTER(CheckPointManager, "CheckPointManager");
	// ゴール
	REGISTER(Goal, "Goal");
	// コイン
	REGISTER(Coin, "Coin");
	REGISTER(CoinManager, "CoinManager");
	// 影情報管理
	REGISTER(ShadowManager, "ShadowManager");
	// 選択メニュー
	REGISTER(SelectMenu, "SelectMenu");
	// カーソル
	REGISTER(InteractCursor, "InteractCursor");
	// Z: はなす
	REGISTER(Z2Talk, "Z2Talk");
	// 上下の黒帯
	REGISTER(BlackBelt, "BlackBelt");
	// メッセージウィンドウ
	REGISTER(MessageWindow, "MessageWindow");
	// ターゲット照準
	REGISTER(TargetPoint, "TargetPoint");
	// ポーズ画面
	REGISTER(SideMenu, "SideMenu");
	// 操作方法
	REGISTER(HideAndDisplay, "HideAndDisplay");
	// 画面端UI
	REGISTER(SideUI, "SideUI");
}
