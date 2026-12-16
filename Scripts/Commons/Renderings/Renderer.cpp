/*
 * FileName:     Renderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * 描画
 */

#include "Pch.h"
#include "Renderer.h"

#include "Image/Image.h"
#include "Text/Text.h"
#include "TextMesh/TextMesh.h"

// コンストラクタ
Renderings::Renderer::Renderer()
	: OnlyOne{ typeid(Renderer) }
	, m_modelRenderer{}
	, m_imageRenderer{}
	, m_textRenderer{}
	, m_textMeshRenderer{}
	, m_colliderRenderer{}
	, m_renderMode{}
	, m_spriteBatch{}
{
}

// 初期化処理
void Renderings::Renderer::Initialize
(
	Ref<ID3D11Device5>               deviceRef,
	Ref<ID3D11DeviceContext4>        contextRef,
	Ref<const DirectX::CommonStates> commonStatesRef
)
{
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(contextRef.Get());

	// モデル描画の初期化
	m_modelRenderer.Initialize(deviceRef, contextRef, commonStatesRef);
	// 当たり判定描画の初期化
	m_colliderRenderer.Initialize(deviceRef, contextRef, commonStatesRef);
}

// 描画処理
void Renderings::Renderer::Render(Ref<ID3D11DeviceContext4> contextRef, Ref<const DirectX::CommonStates> commonStatesRef)
{
	// 画像のポインタリストをソート
	m_imageRenderer.SortImageRefs();
	// 画像のポインタリスト
	const auto& imageRefs = m_imageRenderer.GetImageRefs();

	// テキストの参照リストをソート
	m_textRenderer.SortTextRefs();
	// テキストの参照リスト
	const auto& textRefs = m_textRenderer.GetTextRefs();

	// テキストメッシュの参照リストをソート
	m_textMeshRenderer.SortTextMeshRefs();
	// テキストメッシュの参照リスト
	const auto& textMeshRefs = m_textMeshRenderer.GetTextMeshRefs();

	// 画像イテレータ
	auto itImage = imageRefs.begin();
	// テキストイテレータ
	auto itText = textRefs.begin();
	// テキストメッシュイテレータ
	auto itTextMesh = textMeshRefs.begin();

	// テキストを描画したか
	bool wasDrawText = false;

	// 画像を描画
	m_spriteBatch->Begin(DirectX::SpriteSortMode_Immediate);
	while (itImage != imageRefs.end() || itTextMesh != textMeshRefs.end())
	{
		// 画像を描画するかどうか
		bool drawImage =
			itTextMesh == textMeshRefs.end() ||
			itImage != imageRefs.end() && itImage->Get()->GetOrderInLayer() <= itTextMesh->Get()->GetOrderInLayer();

		if (drawImage)
		{
			// レイヤーが 0 以上になったら中断
			if (itImage->Get()->GetOrderInLayer() >= 0)
			{
				break;
			}

			m_imageRenderer.Draw(*itImage, contextRef, Ref{ *m_spriteBatch.get() });
			itImage++;
		}
		else
		{
			// レイヤーが 0 以上になったら中断
			if (itTextMesh->Get()->GetOrderInLayer() >= 0)
			{
				break;
			}

			m_textMeshRenderer.Draw(*itTextMesh, contextRef, Ref{ *m_spriteBatch.get() }, m_renderMode != RenderMode::Model);
			itTextMesh++;
		}
	}
	m_spriteBatch->End();
	// テキストを描画
	m_textRenderer.Begin();
	while (itText != textRefs.end())
	{
		// レイヤーが 0 以上になったら中断
		if (itText->Get()->GetOrderInLayer() >= 0)
		{
			break;
		}

		m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
		itText++;
	}
	m_textRenderer.End();

	// モデルの描画
	if (m_renderMode != RenderMode::Collider)
	{
		m_modelRenderer.Render(true);
	}
	// 当たり判定の描画
	if (m_renderMode != RenderMode::Model)
	{
		m_colliderRenderer.Render();
	}

	// 画像を描画
	m_spriteBatch->Begin(DirectX::SpriteSortMode_Immediate, commonStatesRef->NonPremultiplied());
	while (itImage != imageRefs.end() || itTextMesh != textMeshRefs.end())
	{
		// 画像を描画するかどうか
		bool drawImage =
			itTextMesh == textMeshRefs.end() ||
			itImage != imageRefs.end() && itImage->Get()->GetOrderInLayer() <= itTextMesh->Get()->GetOrderInLayer();

		if (drawImage)
		{
			m_imageRenderer.Draw(*itImage, contextRef, Ref{ *m_spriteBatch.get() });
			itImage++;
		}
		else
		{
			m_textMeshRenderer.Draw(*itTextMesh, contextRef, Ref{ *m_spriteBatch.get() }, m_renderMode != RenderMode::Model);
			itTextMesh++;
		}
	}
	m_spriteBatch->End();
	// テキストを描画
	m_textRenderer.Begin();
	while (itText != textRefs.end())
	{
		m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
		itText++;
	}
	m_textRenderer.End();
}

// 描画モードを返る
void Renderings::Renderer::ChangeRenderMode()
{
	m_renderMode = static_cast<RenderMode>((static_cast<int>(m_renderMode) + 1) % static_cast<int>(RenderMode::Length));
}
