/*
 * FileName:     SideUI.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * 画面端UI
 */

#include "Pch.h"
#include "SideUI.h"

#include "../HideAndDisplay/HideAndDisplay.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"

// コンストラクタ
SideUI::SideUI(const ComponentDesc& desc)
	: Component{ desc }
	, HideTime{}
	, m_displayTimer{}
	, m_hideAndDisplay{ GetOwner()->GetNullComponent<HideAndDisplay>() }
{
}

// 初期値を設定
void SideUI::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ HideTime }, "HideTime");
	serializer.Load(json);
}

// 初期化処理
void SideUI::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_hideAndDisplay = GetOwner()->GetComponent<HideAndDisplay>();

	m_displayTimer.Initialize(0.0f, 0.0f, HideTime);
}

// 更新処理
void SideUI::Update(float elapsedTime, bool isHide)
{
	// 隠す
	if (isHide)
	{
		m_displayTimer = 0.0f;
	}
	// 表示する
	else
	{
		m_displayTimer += elapsedTime;
	}

	m_hideAndDisplay->Update(elapsedTime, m_displayTimer.IsMax());
}
