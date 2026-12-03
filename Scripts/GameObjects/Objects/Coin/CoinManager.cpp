/*
 * FileName:     CoinManager.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * コイン管理
 */

#include "Pch.h"
#include "CoinManager.h"

#include "Coin.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/GameObjects/Particles/BrightParticle.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"
#include "Scripts/Commons/Renderings/ICameraScreen.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"

// コンストラクタ
CoinManager::CoinManager(const ComponentDesc& desc)
	: Component{ desc }
	, m_coinRefs{}
	, m_iCameraScreenRef{ GetOwner()->GetNullComponent<Renderings::ICameraScreen>().Const() }
	, m_transformRef{ GetOwner()->GetNullComponent<Transform>() }
	, m_particleManagerRef{ GetOwner()->GetNullComponent<Renderings::ParticleManager>() }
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
	m_transformRef = GetOwner()->GetComponent<Transform>();
	m_particleManagerRef = GetOwner()->GetComponent<Renderings::ParticleManager>();

	// カメラ画面を設定
	m_particleManagerRef->AddICameraScreenRef(m_iCameraScreenRef);
}

// 更新処理
void CoinManager::Update(float elapsedTime)
{
	// コインごとに更新
	for (Ref coin : m_coinRefs)
	{
		coin->Update(elapsedTime);
	}

	// パーティクル管理の更新
	m_particleManagerRef->Update(elapsedTime);
}

// プレイヤーとの当たり判定
void CoinManager::PlayerCollide(const Math::Box& player, const std::optional<Math::Line>& wire)
{
	for (int i = 0; i < m_coinRefs.size(); i++)
	{
		// 参照
		Ref coinRef = m_coinRefs.at(i);
		// コインの直方体
		const Math::Box& coinBox = coinRef->GetBox();

		if (Math::Geometry::IsCollide(coinBox, player) || (wire ? Math::Geometry::IsCollide(wire.value(), coinBox) : false))
		{
			// パーティクルを再生
			m_transformRef->SetPosition(coinBox.position);
			m_particleManagerRef->Play<BrightParticle>();
			// コインを破棄
			m_coinRefs.erase(m_coinRefs.begin() + i);
			Destroy(coinRef->GetOwner());
			i--;
		}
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
