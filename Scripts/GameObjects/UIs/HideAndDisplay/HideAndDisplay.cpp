/*
 * FileName:     HideAndDisplay.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * 画面端UI
 */

#include "Pch.h"
#include "HideAndDisplay.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/RectTransform.h"
#include "Scripts/Commons/Renderings/TextMesh/TextMesh.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

 // コンストラクタ
HideAndDisplay::HideAndDisplay(const ComponentDesc& desc)
	: Component{ desc }
	, MoveTime{}
	, DisplayPosition{}
	, HidePosition{}
	, m_isDisplay{}
	, m_position{}
	, m_alpha{}
	, m_transformRef{ GetOwner()->GetNullComponent<RectTransform>() }
	, m_textMeshPtr{}
{
}

// 初期値を設定
void HideAndDisplay::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ MoveTime }, "MoveTime");
	serializer.AddParameter(Ref{ DisplayPosition }, "DisplayPosition");
	serializer.AddParameter(Ref{ HidePosition }, "HidePosition");
	serializer.AddParameter(Ref{ m_isDisplay }, "IsDisplay");
	serializer.Load(json);
}

// 初期化処理
void HideAndDisplay::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_transformRef = GetOwner()->GetComponent<RectTransform>();
	m_textMeshPtr = GetOwner()->TryGetComponent<Renderings::TextMesh>();

	m_position.SetMovement(HidePosition, 0.0f);
	m_alpha.SetMovement(0.0f, 0.0f);

	m_transformRef->SetPosition(m_isDisplay ? DisplayPosition : HidePosition);
	if (m_textMeshPtr)
	{
		m_textMeshPtr->SetFontAlpha(m_isDisplay ? 1.0f : 0.0f);
		m_textMeshPtr->SetOutlineAlpha(m_isDisplay ? 1.0f : 0.0f);
	}
}

// 更新処理
void HideAndDisplay::Update(float elapsedTime, bool isDisplay)
{
	if (m_isDisplay && !isDisplay)
	{
		m_isDisplay = false;
		m_position.SetMovement(HidePosition, MoveTime, Easing::Type::Quart, Easing::InOut::Out);
		m_alpha.SetMovement(0.0f, MoveTime, Easing::Type::Quart, Easing::InOut::Out);
	}
	else if (!m_isDisplay && isDisplay)
	{
		m_isDisplay = true;
		m_position.SetMovement(DisplayPosition, MoveTime, Easing::Type::Quart, Easing::InOut::Out);
		m_alpha.SetMovement(1.0f, MoveTime, Easing::Type::Quart, Easing::InOut::Out);
	}

	m_position.Tick(elapsedTime);
	m_alpha.Tick(elapsedTime);

	// 各コンポーネントに適用
	m_transformRef->SetPosition(m_position.GetMovement());
	if (m_textMeshPtr)
	{
		m_textMeshPtr->SetFontAlpha(m_alpha.GetMovement());
		m_textMeshPtr->SetOutlineAlpha(m_alpha.GetMovement());
	}
}
