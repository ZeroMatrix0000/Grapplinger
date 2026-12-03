/*
 * FileName:     PlayerStateDefeat.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * プレイヤーの敗北状態
 */

#pragma once

#include "PlayerState.h"

 // プレイヤーのフリーズ状態
class PlayerStateDefeat : public PlayerState
{

public:


	/* メンバ関数 */

	// コンストラクタ
	PlayerStateDefeat(bool isFalling);

	// 開始処理
	void Enter(Ref<PlayerInternals> internalsRef) override;
	// 更新処理
	void Update(Ref<PlayerInternals> internalsRef, float elapsedTime) override;
	// 終了処理
	void Exit(Ref<PlayerInternals> internalsRef) override;

	// 座標補正
	void PositionCorrect(Ref<PlayerInternals> internalsRef, float distance, const Math::Vector3& direction, bool isWall) override;


private:


	/* メンバ変数 */

	// 落下死かどうか
	bool m_isFalling;


};
