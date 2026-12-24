/*
 * FileName:     SlimeMoveParticle.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライム移動パーティクル
 */

#pragma once

#include "Scripts/Commons/Renderings/Particle/Particle.h"

// スライム移動パーティクル
class SlimeMoveParticle : public Renderings::Particle
{

public:


	/* メンバ関数 */

	// コンストラクタ
	SlimeMoveParticle(Ref<Systems::IResources> iResources);

	// 初期化処理
	void Initalize(Ref<const Transform> transformRef) override;

	// 更新処理
	void Update(float elapsedTime) override;


private:


	/* メンバ変数 */

	// 大きさ
	Easing::Value<Math::Vector3> m_scale;

};
