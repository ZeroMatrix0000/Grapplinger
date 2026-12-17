/*
 * FileName:     TextMesh.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/17
 *
 * テキストメッシュ
 */

#include "Pch.h"
#include "TextMesh.h"

#include "ITextMeshRenderer.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/GameObjects/IGameObjectFinder.h"
#include "Scripts/Commons/Systems/IResources.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
Renderings::TextMesh::TextMesh(const ComponentDesc& desc, Ref<ITextMeshRenderer> iTextMeshRenderer, Ref<Systems::IResources> iResources)
	: Component{ desc }
	, m_str{}
	, m_font{ iResources->GetNullFont() }
	, m_fontSize{ 24.0f }
	, m_fontColor{ DirectX::Colors::White }
	, m_textAlignment{}
	, m_paragraphAlignment{}
	, m_lineSpace{ 1.5f }
	, m_outlineRatio{ 0.0f }
	, m_outlineColor{ DirectX::Colors::Black }
	, m_orderInLayer{}
	, m_transformRef{ GetOwner()->GetNullComponent<RectTransform>().Const() }
	, m_canvasRef{ GetOwner()->GetNullComponent<Canvas>().Const() }
	, m_iTextMeshRenderer{ iTextMeshRenderer }
	, m_iResources{ iResources }
{
	// テキストメッシュ描画に参照を追加
	m_iTextMeshRenderer->AddTextMeshRef(Ref{ *this }.Const());
}

// デストラクタ
Renderings::TextMesh::~TextMesh()
{
	// テキストメッシュ描画から参照を削除
	m_iTextMeshRenderer->RemoveTextMeshRef(Ref{ *this }.Const());
}

// 初期値を設定
void Renderings::TextMesh::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	std::wstring str = m_str.GetSourceStr();
	bool isDecoration = m_str.IsDecoration();
	std::string fontName{};

	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ str }, "Str");
	serializer.AddParameter(Ref{ isDecoration }, "IsDecoration");
	serializer.AddParameter(Ref{ fontName }, "FontName");
	serializer.AddParameter(Ref{ m_fontSize }, "FontSize");
	serializer.AddParameter(Ref{ m_fontColor }, "FontColor");
	serializer.AddParameter(Ref{ m_textAlignment }, "TextAlignment");
	serializer.AddParameter(Ref{ m_paragraphAlignment }, "ParagraphAlignment");
	serializer.AddParameter(Ref{ m_lineSpace }, "LineSpace");
	serializer.AddParameter(Ref{ m_outlineRatio }, "OutlineRatio");
	serializer.AddParameter(Ref{ m_outlineColor }, "OutlineColor");
	serializer.AddParameter(Ref{ m_orderInLayer }, "OrderInLayer");
	serializer.AddParameter(m_canvasRef.Nest(), "Canvas");
	serializer.Load(json);

	m_str.SetIsDecoration(isDecoration);
	m_str.SetStr(str);

	if (!fontName.empty())
	{
		m_font = m_iResources->GetFont(fontName);
	}
}

// 初期化処理
void Renderings::TextMesh::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_transformRef = GetConstOwner()->GetConstComponent<RectTransform>();
}
