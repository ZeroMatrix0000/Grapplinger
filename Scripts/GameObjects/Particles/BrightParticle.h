/*
 * FileName:     BrightParticle.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * 輝きパーティクル
 */

#pragma once

#include "Scripts/Commons/Renderings/Particle/Particle.h"

// 輝きパーティクル
class BrightParticle : public Renderings::Particle
{

public:


	/* メンバ関数 */

	// コンストラクタ
	BrightParticle(Ref<Systems::IResources> iResources);

	// 初期化処理
	void Initalize(Ref<const Transform> transformRef) override;

	// 更新処理
	void Update(float elapsedTime) override;


private:


	/* 定数 */

	// 要素数
	static constexpr int ELEMENT_COUNT = 12;


	/* メンバ変数 */

	// 方向
	std::vector<Math::Vector3> m_directions;
	// 速さ
	Easing::Value<float> m_speed;
	// 大きさ
	Easing::Value<Math::Vector3> m_scale;

};
