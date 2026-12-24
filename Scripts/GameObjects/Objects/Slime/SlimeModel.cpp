/*
 * FileName:     SlimeModel.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライムのモデル
 */

#include "Pch.h"
#include "SlimeModel.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Renderings/Model3D/Model3D.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
SlimeModel::SlimeModel(const ComponentDesc& desc)
	: Component{ desc }
	, BreathingCycle{}
	, BreathingIntensity{}
	, m_breathingCycle{}
	, m_breathingIntensity{}
	, m_transformRef{ GetOwner()->GetNullComponent<Transform>() }
{
}

// 初期値を設定
void SlimeModel::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ BreathingCycle }, "BreathingCycle");
	serializer.AddParameter(Ref{ BreathingIntensity }, "BreathingIntensity");
	serializer.Load(json);

	m_breathingCycle.Initialize(Random::GetFloatRange(0.0f, BreathingCycle), 0.0f, BreathingCycle);
	m_breathingIntensity.SetValue(0.0f);
}

// 初期化処理
void SlimeModel::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_transformRef = GetOwner()->GetComponent<Transform>();
}

// 更新処理
void SlimeModel::Update(float elapsedTime, Ref<const Slime> slimeRef)
{
	// 移動
	Translate(elapsedTime, slimeRef);
	// 回転
	Rotate(elapsedTime, slimeRef);
	// スケーリング
	Scaling(elapsedTime, slimeRef);
}

// 移動
void SlimeModel::Translate(float elapsedTime, Ref<const Slime> slimeRef)
{
}

// 回転
void SlimeModel::Rotate(float elapsedTime, Ref<const Slime> slimeRef)
{
}

// スケーリング
void SlimeModel::Scaling(float elapsedTime, Ref<const Slime> slimeRef)
{
	// 呼吸の強さ
	float intensity = Math::Sin(m_breathingCycle.GetRatio() * 2.0f * Math::PI) * BreathingIntensity;
	m_breathingIntensity.SetTarget(intensity);

	m_breathingCycle += elapsedTime;
	m_breathingIntensity.Tick(elapsedTime);

	Math::Vector3 scale = m_transformRef->GetScale();
	scale.x -= intensity / 2.0f;
	scale.y += intensity;
	scale.z -= intensity / 2.0f;
	m_transformRef->SetScale(scale);
}

// 映るカメラ画面の参照を追加
void SlimeModel::AddICameraScreenRef(Ref<const Renderings::ICameraScreen> iCameraScreenRef)
{
	GetOwner()->GetComponent<Renderings::Model3D>()->AddICameraScreenRef(iCameraScreenRef);
}

// トランスフォームを設定
void SlimeModel::SetTransform(Ref<const Transform> transformRef)
{
	m_transformRef->SetPosition(transformRef->GetPosition());
	m_transformRef->SetRotation(transformRef->GetRotation());
	m_transformRef->SetScale(transformRef->GetScale());
}
