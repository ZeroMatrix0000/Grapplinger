/*
 * FileName:     PlayerState.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * プレイヤーの状態
 */

#pragma once

#include "Scripts/Commons/Systems/State.h"

struct PlayerInternals;

// プレイヤーの状態
class PlayerState : public Systems::State<PlayerInternals>
{

public:


	/* メンバ関数 */

	// コンストラクタ
	PlayerState() = default;
	// デストラクタ
	virtual ~PlayerState() = default;

	// 座標補正
	virtual void PositionCorrect(Ref<PlayerInternals> internalsRef, float distance, const Math::Vector3& direction, bool isWall) = 0;

};
