/*
 * FileName:     Coin.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * コイン
 */

#include "Pch.h"
#include "Coin.h"

#include "../Shadow/Shadow.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Renderings/Model3D/Model3D.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
Coin::Coin(const ComponentDesc& desc)
	: Component{ desc }
	, m_rotateSpeed{}
	, m_order{}
	, m_transformRef{ GetOwner()->GetNullComponent<Transform>() }
	, m_boxColliderRef{ GetOwner()->GetNullComponent<Colliders::BoxCollider>() }
{
}

// 初期値を設定
void Coin::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ m_rotateSpeed }, "RotateSpeed");
	serializer.AddParameter(Ref{ m_order }, "Order");
	serializer.Load(json);
}

// 初期化処理
void Coin::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_transformRef = GetOwner()->GetComponent<Transform>();
	m_boxColliderRef = GetOwner()->GetComponent<Colliders::BoxCollider>();
	m_boxColliderRef->ApplyTransform();

	// 影を追加
	iGameObjectFinder->Find("ShadowManager")->AcceptMessage("AddShadow", Shadow{ m_transformRef, 0.75f });
	// コイン管理に追加
	iGameObjectFinder->Find("CoinManager")->AcceptMessage("AddCoin", Ref{ *this });
}

// 更新処理
void Coin::Update(float elapsedTime)
{
	// 回転
	m_transformRef->Rotate(Math::Euler{ 0.0f, m_rotateSpeed * elapsedTime, 0.0f }.CreateQuaternion());
	m_boxColliderRef->ApplyTransform();
}

// カメラ画面の参照を追加
void Coin::AddICameraScreenRef(Ref<const Renderings::ICameraScreen> iCameraScreenRef)
{
	GetOwner()->GetComponent<Renderings::Model3D>()->AddICameraScreenRef(iCameraScreenRef);
	m_boxColliderRef->AddICameraScreenRef(iCameraScreenRef);
}

// 当たり判定の取得
const Math::Box& Coin::GetBox() const
{
	return m_boxColliderRef->GetWorldBox();
}
