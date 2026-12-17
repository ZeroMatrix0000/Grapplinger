/*
 * FileName:     TextMeshRenderer.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ描画
 */

#include "Pch.h"
#include "TextMeshRenderer.h"

#include "TextMesh.h"
#include "Font.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/RectTransform.h"
#include "Scripts/Commons/Renderings/Canvas.h"
#include "Scripts/Commons/Renderings/Shader/PixelShader.h"
#include "Scripts/Commons/Systems/IErrorMessage.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
Renderings::TextMeshRenderer::TextMeshRenderer()
	: m_helper{ Ref{ *this } }
	, m_textMeshRefs{}
	, m_pBasicShader{}
	, m_pTextMeshShader{}
{
}

// 描画処理
void Renderings::TextMeshRenderer::Draw
(
	Ref<const TextMesh> textMeshRef,
	Ref<ID3D11DeviceContext4> contextRef,
	Ref<DirectX::SpriteBatch> spriteBatchRef,
	bool isDebug
)
{
	// 空文字列かサイズが 0 以下か色が透明なら何もしない
	if (textMeshRef->GetStr().empty() || textMeshRef->GetFontSize() <= 0.0f || textMeshRef->GetFontColor().A() == 0.0f)
	{
		return;
	}

	// 所有者
	Ref owner = textMeshRef->GetConstOwner();
	if (owner == textMeshRef->GetNullGameObject().Const())
	{
		return;
	}

	// フォント
	Ref<const Font> font = textMeshRef->GetFont();
	if (!font->IsInitialized())
	{
		// エラーメッセージを追加
		Systems::IErrorMessage::GetInstance()->AddMessage(Utility::FormatWString
		(
			L"Font が設定されていません。 | name: %s",
			Utility::string2wstring(owner->GetName()).c_str()
		));
		return;
	}

	// テキストメッシュの所有者の2Dトランスフォーム
	Ref transformRef = textMeshRef->GetTransformRef();
	if (transformRef == owner->GetNullComponent<RectTransform>().Const())
	{
		return;
	}

	// テキストメッシュが映るキャンバス
	Ref<const Canvas> canvasRef = textMeshRef->GetCanvasRef();
	if (canvasRef == owner->GetNullComponent<Canvas>().Const())
	{
		return;
	}

	// キャンバスの表示倍率
	float canvasRatio = canvasRef->GetRatio();

	// 長方形をキャンバス情報とピボットとアンカーに沿って移動
	Math::Rect transformRect = m_helper.AdjustRect
	(
		canvasRef->GetSize(),
		canvasRatio,
		transformRef->GetRect(),
		transformRef->GetPivot(),
		transformRef->GetAnchor()
	);

	// フォントサイズ
	float fontSize = textMeshRef->GetFontSize() * canvasRatio;

	// グリフ
	std::vector<std::vector<Ref<const Font::Glyph>>> glyphs = m_helper.GetGlyphs(textMeshRef->GetStr(), font);

	// 角度
	float angleRad = Math::Deg2Rad(transformRef->GetAngle());
	// X軸
	Math::Vector2 vx = Math::Vector2{ Math::Cos(angleRad), Math::Sin(angleRad) };
	// Y軸
	Math::Vector2 vy = Math::Vector2{ -Math::Sin(angleRad), Math::Cos(angleRad) };

	// 行ごとの開始位置
	std::vector<Math::Vector2> basePositions = m_helper.CalcBasePositions
	(
		glyphs,
		textMeshRef,
		font,
		fontSize,
		transformRect,
		transformRef->GetPivot(),
		vx,
		vy
	);

	if (isDebug)
	{
		// テクスチャをそのまま描画
		m_helper.Draw
		(
			glyphs,
			basePositions,
			font,
			fontSize,
			Math::Color{ 1.0f, 1.0f, 1.0f, 1.0f },
			angleRad,
			vx,
			vy,
			spriteBatchRef
		);
	}
	else
	{
		// ピクセルシェーダを設定
		contextRef->PSSetShader(m_pTextMeshShader->GetD3DShaderRef().Get(), nullptr, 0);

		// アウトラインがあるなら
		if (textMeshRef->GetOutlineRatio() > 0.0f)
		{
			// 定数バッファを設定
			m_pTextMeshShader->GetConstantBufferRef()->SetVariable("OutlineRatio", textMeshRef->GetOutlineRatio());
			m_pTextMeshShader->SetConstantBuffer(0, contextRef);


			// 描画
			m_helper.Draw
			(
				glyphs,
				basePositions,
				font,
				fontSize,
				textMeshRef->GetOutlineColor(),
				angleRad,
				vx,
				vy,
				spriteBatchRef
			);

			// 定数バッファを元に戻す
			m_pTextMeshShader->GetConstantBufferRef()->SetVariable("OutlineRatio", 0.0f);
			m_pTextMeshShader->SetConstantBuffer(0, contextRef);
		}

		// 描画
		m_helper.Draw
		(
			glyphs,
			basePositions,
			font,
			fontSize,
			textMeshRef->GetFontColor(),
			angleRad,
			vx,
			vy,
			spriteBatchRef
		);

		// ピクセルシェーダをデフォルトに戻す
		contextRef->PSSetShader(m_pBasicShader->GetD3DShaderRef().Get(), nullptr, 0);
	}
}

// テキストメッシュの参照を追加
void Renderings::TextMeshRenderer::AddTextMeshRef(Ref<const TextMesh> textMeshRef)
{
	m_textMeshRefs.push_back(textMeshRef);
}

// テキストメッシュの参照を削除
void Renderings::TextMeshRenderer::RemoveTextMeshRef(Ref<const TextMesh> textMeshRef)
{
	auto it = std::ranges::find(m_textMeshRefs, textMeshRef);
	if (it != m_textMeshRefs.end())
	{
		m_textMeshRefs.erase(it);
	}
}

// テキストメッシュの参照リストをソート
void Renderings::TextMeshRenderer::SortTextMeshRefs()
{
	// レイヤー順にソート
	std::ranges::sort(m_textMeshRefs, [](Ref<const TextMesh> ref1, Ref<const TextMesh> ref2)
		{
			return ref1->GetOrderInLayer() < ref2->GetOrderInLayer();
		});
}
