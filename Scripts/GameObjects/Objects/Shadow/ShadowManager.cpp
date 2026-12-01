/*
 * FileName:     ShadowManager.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * 影情報管理
 */

#include "Pch.h"
#include "ShadowManager.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Renderings/Shader/ConstantBuffer.h"

// コンストラクタ
ShadowManager::ShadowManager(const ComponentDesc& desc)
	: Component{ desc }
{
}

// 初期値を設定
void ShadowManager::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 初期化処理
void ShadowManager::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 定数バッファを更新
void ShadowManager::UpdateConstantBuffer(Ref<Renderings::ConstantBuffer> constantBufferRef) const
{
	constantBufferRef->SetVariable("ShadowCount", static_cast<int>(m_shadows.size()));
	for (size_t i = 0; i < m_shadows.size(); i++)
	{
		constantBufferRef->SetVariable("ShadowPosition", m_shadows[i].transformRef->GetPosition(), 16 * i);
		constantBufferRef->SetVariable("ShadowRadius", m_shadows[i].radius, 16 * i);
	}
}

// メッセージを受け取る
void ShadowManager::AcceptMessage(const std::string& message, const std::any& value)
{
	if (message == "AddShadow")
	{
		Shadow shadow = std::any_cast<Shadow>(value);
		shadow.transformRef->GetOwner()->AddMethodWhenDestroy([&, shadow] { DeleteTarget(shadow.transformRef); });
		m_shadows.push_back(shadow);
	}
}

// 影情報を削除
void ShadowManager::DeleteTarget(Ref<Transform> transformRef)
{
	m_shadows.erase(std::ranges::find_if(m_shadows, [transformRef](const Shadow& a) { return a.transformRef == transformRef; }));
}
