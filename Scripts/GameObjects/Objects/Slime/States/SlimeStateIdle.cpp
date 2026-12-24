/*
 * FileName:     SlimeStateIdle.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/11/02
 *
 * スライムの待機状態
 */

#include "Pch.h"
#include "SlimeStateIdle.h"

#include "SlimeStateMove.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"

// コンストラクタ
SlimeStateIdle::SlimeStateIdle(float time)
	: m_timer{}
{
	m_timer.Initialize(0.0f, 0.0f, time);
}

// 開始処理
void SlimeStateIdle::Enter(Ref<SlimeInternals> internalsRef)
{
}

// 更新処理
void SlimeStateIdle::Update(Ref<SlimeInternals> internalsRef, float elapsedTime)
{
	// パーティクルの更新
	internalsRef->particleManagerRef->Update(elapsedTime);

	m_timer += elapsedTime;
	if (m_timer.IsMax())
	{
		float r = Random::GetFloatRange(0.0f, internalsRef->MoveAreaRadius);
		float theta = Random::GetFloatRange(0.0f, 2.0f * Math::PI);
		Math::Quaternion q = Math::Quaternion::CreateFromYawPitchRoll(theta, 0.0f, 0.0f);
		Math::Vector3 d = Math::Vector3::Transform(Math::Vector3::UnitZ, q) * r;
		// 移動目標値
		Math::Vector3 target = internalsRef->basePosition + d;
		// 方向
		Math::Vector3 direction = target - internalsRef->transformRef->GetPosition();
		direction.Normalize();

		q = Math::Quaternion::FromToRotation(Math::Vector3::UnitZ, direction);

		internalsRef->rotation.SetTarget(q);

		SetNextState(std::make_unique<SlimeStateMove>
			(
				Random::GetFloatRange(internalsRef->MoveTimeMin, internalsRef->MoveTimeMax),
				direction
			));
	}
}

// 終了処理
void SlimeStateIdle::Exit(Ref<SlimeInternals> internalsRef)
{
}
