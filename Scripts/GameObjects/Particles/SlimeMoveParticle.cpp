/*
 * FileName:     SlimeMoveParticle.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライム移動パーティクル
 */

#include "Pch.h"
#include "SlimeMoveParticle.h"

#include "Scripts/Commons/Components/Transform.h"

// コンストラクタ
SlimeMoveParticle::SlimeMoveParticle(Ref<Systems::IResources> iResources)
	: Particle{ iResources }
	, m_scale{}
{
}

// 初期化処理
void SlimeMoveParticle::Initalize(Ref<const Transform> transformRef)
{
	// 更新情報
	UpdateElement* pUpdateElement{};
	// 描画情報
	RenderElement* pRenderElement{};
	AddElement(&pUpdateElement, &pRenderElement);

	// 管理者の位置に移動
	pUpdateElement->position = transformRef->GetPosition();

	float r = Random::GetFloatRange(0.0f, 0.5f);
	float theta = Random::GetFloatRange(0.0f, 2.0f * Math::PI);
	Math::Quaternion q = Math::Quaternion::CreateFromYawPitchRoll(theta, 0.0f, 0.0f);
	Math::Vector3 direction = Math::Vector3::Transform(Math::Vector3::UnitZ, q);
	// ランダムに移動
	pUpdateElement->position += direction * r;

	// ランダムに回転
	pUpdateElement->rotation = Math::Euler
	{
		Random::GetFloatRange(0.0f, 360.0f),
		Random::GetFloatRange(0.0f, 360.0f),
		Random::GetFloatRange(0.0f, 360.0f)
	}.CreateQuaternion();
	// 拡大
	pUpdateElement->scale = Math::Vector3::One * 0.25f;

	// モデルを設定
	SetModelSource("Box", Ref{ *pRenderElement });
	pRenderElement->color = Math::Color{ 0.0f, 0.760694f, 0.025336f, 1.0f };

	ApplyTransform();

	m_scale.SetMovement(Math::Vector3::One * 0.25f, Math::Vector3::Zero, 1.0f, Easing::Type::Sine, Easing::InOut::In);
}

// 更新処理
void SlimeMoveParticle::Update(float elapsedTime)
{
	// 移動が終わったら消す
	if (!m_scale.IsMoving())
	{
		Destroy();
		return;
	}

	// 大きさの更新
	m_scale.Tick(elapsedTime);

	// 拡大
	GetUpdateElementRef(0)->scale = m_scale.GetMovement();

	ApplyTransform();
}
