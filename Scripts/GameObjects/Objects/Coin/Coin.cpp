/*
 * FileName:     Coin.h
 * Author:       Takao Hayata
 * Last Updated: 2026/11/30
 *
 * コイン
 */

#include "Pch.h"
#include "Coin.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Renderings/Model3D/Model3D.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
Coin::Coin(const ComponentDesc& desc)
	: Component{ desc }
	, m_boxColliderRef{ GetOwner()->GetNullComponent<Colliders::BoxCollider>() }
	, m_iCameraScreenRef{ GetOwner()->GetNullComponent<Renderings::ICameraScreen>().Const() }
{
}

// 初期値を設定
void Coin::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(m_iCameraScreenRef.Nest(), "CameraScreen");
	serializer.Load(json);
}

// 初期化処理
void Coin::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_boxColliderRef = GetOwner()->GetComponent<Colliders::BoxCollider>();
	m_boxColliderRef->ApplyTransform();

	// カメラを追加
	GetOwner()->GetComponent<Renderings::Model3D>()->AddICameraScreenRef(m_iCameraScreenRef);
	m_boxColliderRef->AddICameraScreenRef(m_iCameraScreenRef);
}

// 更新処理
void Coin::Update(float elapsedTime)
{
}
