/*
 * FileName:     SlimeInternals.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライムの内部データ
 */

#include "Pch.h"
#include "SlimeInternals.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Main/IsDerivedRegister.h"

// コンストラクタ
SlimeInternals::SlimeInternals(Ref<GameObject> owner)
	: IdleTimeMin{}
	, IdleTimeMax{}
	, MoveTimeMin{}
	, MoveTimeMax{}
	, MoveAreaRadius{}
	, MoveVelocity{}
	, MoveParticleInterval{}
	, ICameraScreenRef{ owner->GetNullComponent<Renderings::ICameraScreen>().Const() }
	, modelRef{ owner->GetNullComponent<SlimeModel>() }
	, particleManagerRef{ owner->GetNullComponent<Renderings::ParticleManager>() }
	, rotation{}
	, transformRef{ owner->GetNullComponent<Transform>() }
	, boxColliderRef{ owner->GetNullComponent<Colliders::BoxCollider>() }
	, sphereColliderRef{ owner->GetNullComponent<Colliders::SphereCollider>() }
{
}
