/*
 * FileName:     CoinManager.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * コイン管理
 */

#include "Pch.h"
#include "CoinManager.h"

// コンストラクタ
CoinManager::CoinManager(const ComponentDesc& desc)
	: Component{ desc }
{
}

// 初期値を設定
void CoinManager::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 初期化処理
void CoinManager::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 更新処理
void CoinManager::Update(float elapsedTime)
{
}
