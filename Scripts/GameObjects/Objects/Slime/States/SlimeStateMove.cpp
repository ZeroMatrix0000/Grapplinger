/*
 * FileName:     SlimeStateMove.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライムの移動状態
 */

#include "Pch.h"
#include "SlimeStateMove.h"

#include "SlimeStateIdle.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/GameObjects/Particles/SlimeMoveParticle.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Colliders/SphereCollider.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"

// コンストラクタ
SlimeStateMove::SlimeStateMove(float time, const Math::Vector3& direction)
	: m_timer{}
	, m_direction{ direction }
	, m_particleTimer{}
{
	m_timer.Initialize(0.0f, 0.0f, time);
}

// 開始処理
void SlimeStateMove::Enter(Ref<SlimeInternals> internalsRef)
{
}

// 更新処理
void SlimeStateMove::Update(Ref<SlimeInternals> internalsRef, float elapsedTime)
{
	// 回転
	internalsRef->rotation.Tick(elapsedTime);

	// トランスフォームに適用
	internalsRef->transformRef->Translate(m_direction * elapsedTime);
	internalsRef->transformRef->SetRotation(internalsRef->rotation.GetCurrent());
	// トランスフォームを適用
	internalsRef->boxColliderRef->ApplyTransform();
	internalsRef->sphereColliderRef->ApplyTransform();

	// パーティクルの再生
	m_particleTimer += elapsedTime;
	if (m_particleTimer >= internalsRef->MoveParticleInterval)
	{
		m_particleTimer -= internalsRef->MoveParticleInterval;
		internalsRef->particleManagerRef->Play<SlimeMoveParticle>();
	}
	// パーティクルの更新
	internalsRef->particleManagerRef->Update(elapsedTime);

	m_timer += elapsedTime;
	if (m_timer.IsMax())
	{
		SetNextState(std::make_unique<SlimeStateIdle>(Random::GetFloatRange(internalsRef->IdleTimeMin, internalsRef->IdleTimeMax)));
	}
}

// 終了処理
void SlimeStateMove::Exit(Ref<SlimeInternals> internalsRef)
{
}
