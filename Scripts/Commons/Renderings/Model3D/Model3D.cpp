/*
 * FileName:     Model3D.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/23
 *
 * 3Dモデル
 */

#include "Pch.h"
#include "Model3D.h"

#include "../ICameraScreen.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/GameObjects/IGameObjectFinder.h"
#include "Scripts/Commons/Systems/IResources.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

Renderings::Model3D::Model3D(const ComponentDesc& desc, Ref<Systems::IResources> iResources)
	: Component{ desc }
	, m_color{ DirectX::Colors::White }
	, m_transformRef{ GetOwner()->GetNullComponent<Transform>().Const() }
	, m_modelSource{ iResources->GetNullModelSource() }
	, m_iCameraScreenRefs{}
	, m_iResources{ iResources }
{
	// 破棄時にカメラ画面からモデルを削除
	GetOwner()->AddMethodWhenDestroy([&]
		{
			for (Ref iCameraScreenRef : m_iCameraScreenRefs)
			{
				iCameraScreenRef->RemoveModelRef(Ref{ *this }.Const());
			}
		});
}

// 初期値を設定
void Renderings::Model3D::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	std::string modelSourceName{};

	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ modelSourceName }, "ModelSourceName");
	serializer.AddParameter(Ref{ m_color }, "Color");
	serializer.AddParameter(Ref{ m_iCameraScreenRefs }, "CameraScreens");
	serializer.Load(json);

	if (!modelSourceName.empty())
	{
		SetModelSource(modelSourceName);
	}
}

// 初期化処理
void Renderings::Model3D::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_transformRef = GetOwner()->GetConstComponent<Transform>();
}

// モデルソースを設定
void Renderings::Model3D::SetModelSource(const std::string& modelSourceName)
{
	// 描画者からモデルを削除
	for (Ref iCameraScreenRef : m_iCameraScreenRefs)
	{
		iCameraScreenRef->RemoveModelRef(Ref{ *this }.Const());
	}
	m_modelSource = m_iResources->GetModelSource(modelSourceName);
	// 描画者にモデルを追加
	for (Ref iCameraScreenRef : m_iCameraScreenRefs)
	{
		iCameraScreenRef->AddModelRef(Ref{ *this }.Const());
	}
}

// 映るカメラ画面を追加
void Renderings::Model3D::AddICameraScreenRef(Ref<const ICameraScreen> iCameraScreenRef)
{
	if (std::ranges::find(m_iCameraScreenRefs, iCameraScreenRef) == m_iCameraScreenRefs.end())
	{
		m_iCameraScreenRefs.push_back(iCameraScreenRef);
		iCameraScreenRef->AddModelRef(Ref{ *this }.Const());
	}
}

// 映るカメラ画面を削除
void Renderings::Model3D::RemoveICameraScreenRef(Ref<const ICameraScreen> iCameraScreenRef)
{
	auto it = std::ranges::find(m_iCameraScreenRefs, iCameraScreenRef);
	if (it != m_iCameraScreenRefs.end())
	{
		m_iCameraScreenRefs.erase(it);
		iCameraScreenRef->RemoveModelRef(Ref{ *this }.Const());
	}
}
