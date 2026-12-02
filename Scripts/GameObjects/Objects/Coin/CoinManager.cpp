/*
 * FileName:     CoinManager.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * コイン管理
 */

#include "Pch.h"
#include "CoinManager.h"

#include "Coin.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Renderings/ICameraScreen.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"

// コンストラクタ
CoinManager::CoinManager(const ComponentDesc& desc)
	: Component{ desc }
	, m_iCameraScreenRef{ GetOwner()->GetNullComponent<Renderings::ICameraScreen>().Const() }
	, m_coinRefs{}
{
}

// 初期値を設定
void CoinManager::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(m_iCameraScreenRef.Nest(), "CameraScreen");
	serializer.Load(json);
}

// 初期化処理
void CoinManager::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 更新処理
void CoinManager::Update(float elapsedTime)
{
	for (Ref coin : m_coinRefs)
	{
		coin->Update(elapsedTime);
	}
}

// メッセージを受け取る
void CoinManager::AcceptMessage(const std::string& message, const std::any& value)
{
	// コインを追加
	if (message == "AddCoin")
	{
		Ref coinRef = std::any_cast<Ref<Coin>>(value);
		coinRef->AddICameraScreenRef(m_iCameraScreenRef);
		m_coinRefs.push_back(coinRef);
		std::ranges::sort(m_coinRefs, [](Ref<Coin> a, Ref<Coin> b) {return a->GetOrder() < b->GetOrder(); });
	}
}
