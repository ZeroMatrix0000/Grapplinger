/*
 * FileName:     GamePlaySceneInternals.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * ゲームプレイシーンの内部データ
 */

#pragma once

#include "Scripts/Commons/Systems/State.h"

namespace GameObjects
{
	class GameObject;
}
namespace Colliders
{
	class MeshCollider;
	class BoxCollider;
}
namespace Renderings
{
	class Model3D;
	class Image;
	class ICameraScreen;
	class Canvas;
}
class GameContext;
class Player;
class PlayerCamera;
class NPCManager;
class SlimeManager;
class CheckPointManager;
class Goal;
class CoinManager;
class ShadowManager;
class Z2Talk;
class BlackBelt;
class MessageWindow;
class TargetPoint;
class SideMenu;
class SideUI;
class HideAndDisplay;
class ActionManager;

// ゲームプレイシーンの内部データ
struct GamePlaySceneInternals
{

	/* メンバ関数 */

	// コンストラクタ
	GamePlaySceneInternals
	(
		Ref<std::vector<std::unique_ptr<GameObject>>> gameObjectsRef,
		Ref<const GameContext> gameContextRef,
		Ref<GameObject> owner
	);


	/* メンバ変数 */

	// ゲームオブジェクトリストの参照
	Ref<std::vector<std::unique_ptr<GameObject>>> gameObjectsRef;
	// ゲームコンテキストの参照
	Ref<const GameContext> gameContextRef;

	// プレイヤー
	Ref<Player> playerRef;
	// プレイヤーカメラ
	Ref<PlayerCamera> playerCameraRef;

	// NPC管理
	Ref<NPCManager> nPCManagerRef;
	// スライム管理
	Ref<SlimeManager> slimeManagerRef;

	// 地面
	Ref<Colliders::MeshCollider> groundMeshRef;
	Ref<Renderings::Model3D> groundModelRef;

	// 落下判定床
	Ref<Colliders::BoxCollider> deathFloorRef;

	// チェックポイント管理
	Ref<CheckPointManager> checkPointManagerRef;

	// ゴール
	Ref<Goal> goalRef;

	// ゴール
	Ref<CoinManager> coinManagerRef;

	// 影情報管理
	Ref<ShadowManager> shadowManagerRef;

	// レティクル
	Ref<Renderings::Image> reticleRef;

	// Z: はなす
	Ref<Z2Talk> z2TalkRef;

	// 上下の黒帯
	Ref<BlackBelt> blackBeltRef;

	// メッセージウィンドウ
	Ref<MessageWindow> messageWindowRef;

	// ターゲット照準
	Ref<TargetPoint> targetPointRef;

	// ポーズ画面
	Ref<SideMenu> pauseScreenRef;

	// クリア画面
	Ref<SideMenu> clearScreenRef;

	// [Esc]: ポーズ
	Ref<SideUI> escToPauseRef;

	// 操作方法
	Ref<HideAndDisplay> howToRef;
	// 操作方法ヘッダー
	Ref<HideAndDisplay> howToHeaderRef;

	// 背景
	Ref<Renderings::Image> backGroundRef;

	// カメラ画面
	Ref<Renderings::ICameraScreen> iCameraScreenRef;

	// キャンバス
	Ref<Renderings::Canvas> canvasRef;

	// アクション管理
	Ref<ActionManager> actionManagerRef;

};
