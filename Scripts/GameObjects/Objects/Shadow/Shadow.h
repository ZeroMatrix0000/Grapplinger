/*
 * FileName:     Shadow.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * 影情報
 */

#pragma once

namespace Components
{
	class Transform;
}

// 影情報
struct Shadow
{

	/* メンバ関数 */

	// コンストラクタ
	Shadow(Ref<Transform> transformRef, float radius)
		: transformRef{ transformRef }
		, radius{ radius }
	{
	}


	/* メンバ変数 */

	// トランスフォームの参照
	Ref<Transform> transformRef;

	// 半径
	float radius;

};
