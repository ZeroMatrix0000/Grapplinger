/*
 * FileName:     GamePlaySceneInternals.hpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * ゲームプレイシーンの内部データ
 */

#include "Pch.h"
#include "GamePlaySceneInternals.h"

#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/GameObjects/GameObject.h"

GamePlaySceneInternals::GamePlaySceneInternals
(
	Ref<std::vector<std::unique_ptr<GameObject>>> gameObjectsRef,
	Ref<const GameContext> gameContextRef,
	Ref<GameObject> owner
)
	: gameObjectsRef{ gameObjectsRef }
	, gameContextRef{ gameContextRef }
	, playerRef{ owner->GetNullComponent<Player>() }
	, playerCameraRef{ owner->GetNullComponent<PlayerCamera>() }
	, nPCManagerRef{ owner->GetNullComponent<NPCManager>() }
	, slimeManagerRef{ owner->GetNullComponent<SlimeManager>() }
	, groundMeshRef{ owner->GetNullComponent<Colliders::MeshCollider>() }
	, groundModelRef{ owner->GetNullComponent<Renderings::Model3D>() }
	, deathFloorRef{ owner->GetNullComponent<Colliders::BoxCollider>() }
	, checkPointManagerRef{ owner->GetNullComponent<CheckPointManager>() }
	, goalRef{ owner->GetNullComponent<Goal>() }
	, coinManagerRef{ owner->GetNullComponent<CoinManager>() }
	, shadowManagerRef{ owner->GetNullComponent<ShadowManager>() }
	, reticleRef{ owner->GetNullComponent<Renderings::Image>() }
	, z2TalkRef{ owner->GetNullComponent<Z2Talk>() }
	, blackBeltRef{ owner->GetNullComponent<BlackBelt>() }
	, messageWindowRef{ owner->GetNullComponent<MessageWindow>() }
	, targetPointRef{ owner->GetNullComponent<TargetPoint>() }
	, pauseScreenRef{ owner->GetNullComponent<SideMenu>() }
	, clearScreenRef{ owner->GetNullComponent<SideMenu>() }
	, escToPauseRef{ owner->GetNullComponent<SideUI>() }
	, howToRef{ owner->GetNullComponent<HideAndDisplay>() }
	, howToHeaderRef{ owner->GetNullComponent<HideAndDisplay>() }
	, backGroundRef{ owner->GetNullComponent<Renderings::Image>() }
	, iCameraScreenRef{ owner->GetNullComponent<Renderings::ICameraScreen>() }
	, canvasRef{ owner->GetNullComponent<Renderings::Canvas>() }
	, actionManagerRef{ owner->GetNullComponent<ActionManager>() }
{
}
