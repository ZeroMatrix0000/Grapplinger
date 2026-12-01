/*
 * FileName:     CoinManager.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * コイン管理
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

// コイン管理
class CoinManager : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	CoinManager(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime);


private:


	/* メンバ関数 */

};
