/*
 * FileName:     Slime.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライム
 */

#include "Pch.h"
#include "Slime.h"

#include "SlimeModel.h"
#include "States/SlimeStates.h"
#include "../Shadow/Shadow.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Colliders/SphereCollider.h"
#include "Scripts/Commons/Renderings/Model3D/Model3D.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"

// コンストラクタ
Slime::Slime(const ComponentDesc& desc)
	: Component{ desc }
	, m_internals{ GetOwner() }
	, m_currentState{}
{
}

// デストラクタ
Slime::~Slime()
{
}

// 初期値を設定
void Slime::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ m_internals.IdleTimeMin }, "IdleTimeMin");
	serializer.AddParameter(Ref{ m_internals.IdleTimeMax }, "IdleTimeMax");
	serializer.AddParameter(Ref{ m_internals.MoveTimeMin }, "MoveTimeMin");
	serializer.AddParameter(Ref{ m_internals.MoveTimeMax }, "MoveTimeMax");
	serializer.AddParameter(Ref{ m_internals.MoveAreaRadius }, "MoveAreaRadius");
	serializer.AddParameter(Ref{ m_internals.MoveVelocity }, "MoveVelocity");
	serializer.AddParameter(Ref{ m_internals.MoveParticleInterval }, "MoveParticleInterval");
	serializer.AddParameter(m_internals.ICameraScreenRef.Nest(), "CameraScreen");
	serializer.Load(json);
}

// 初期化処理
void Slime::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{

	m_internals.transformRef = GetOwner()->GetComponent<Transform>();
	m_internals.boxColliderRef = GetOwner()->GetComponent<Colliders::BoxCollider>();
	m_internals.sphereColliderRef = GetOwner()->GetComponent<Colliders::SphereCollider>();
	m_internals.boxColliderRef->ApplyTransform();
	m_internals.sphereColliderRef->ApplyTransform();

	m_internals.basePosition = m_internals.transformRef->GetPosition();
	m_internals.rotation.SetValue(m_internals.transformRef->GetRotation());

	// モデルの生成
	Ref obj = Instantiate("Prefab_SlimeModel");
	m_internals.modelRef = obj->GetComponent<SlimeModel>();
	
	m_internals.particleManagerRef = GetOwner()->GetComponent<Renderings::ParticleManager>();

	// カメラを追加
	m_internals.boxColliderRef->AddICameraScreenRef(m_internals.ICameraScreenRef);
	m_internals.sphereColliderRef->AddICameraScreenRef(m_internals.ICameraScreenRef);
	m_internals.modelRef->AddICameraScreenRef(m_internals.ICameraScreenRef);
	m_internals.particleManagerRef->AddICameraScreenRef(m_internals.ICameraScreenRef);

	UpdateModel();

	// スライム管理に追加
	iGameObjectFinder->Find("SlimeManager")->AcceptMessage("AddSlime", Ref{ *this });
	// ターゲット管理に追加
	iGameObjectFinder->Find("TargetPoint")->AcceptMessage("AddTargetObject", m_internals.sphereColliderRef);
	// 影を追加
	iGameObjectFinder->Find("ShadowManager")->AcceptMessage("AddShadow", Shadow{ m_internals.transformRef, 0.75f });

	GetOwner()->AddMethodWhenDestroy([&]
		{
			Destroy(m_internals.modelRef->GetOwner());
		});

	SetState(std::make_unique<SlimeStateIdle>(Random::GetFloatRange(m_internals.IdleTimeMin, m_internals.IdleTimeMax)));
}

// 更新処理
void Slime::Update(float elapsedTime)
{
	// 次の状態に遷移
	std::unique_ptr<Systems::State<SlimeInternals>> nextState{ m_currentState->MoveNextState() };
	if (nextState)
	{
		SetState(std::move(nextState));
	}
	// 状態ごとの処理
	m_currentState->Update(Ref{ m_internals }, elapsedTime);
}

// モデルの更新
void Slime::UpdateModel(float elapsedTime)
{
	m_internals.modelRef->SetTransform(m_internals.transformRef.Const());
	m_internals.modelRef->Update(elapsedTime, Ref{ *this }.Const());
}

// 当たり判定を取得
const Math::Box& Slime::GetBox() const
{
	return m_internals.boxColliderRef->GetWorldBox();
}

// メッセージを受け取る
void Slime::AcceptMessage(const std::string& message, const std::any& value)
{
	// ターゲット化
	if (message == "Targeted")
	{
		SetState(std::make_unique<SlimeStateIdle>());
	}
}

// 状態を変更
void Slime::SetState(std::unique_ptr<Systems::State<SlimeInternals>> state)
{
	if (m_currentState != nullptr)
	{
		m_currentState->Exit(Ref{ m_internals });
	}
	m_currentState = std::move(state);
	m_currentState->Enter(Ref{ m_internals });
}
