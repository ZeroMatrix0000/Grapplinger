/*
 * FileName:     Renderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * 描画
 */

#include "Pch.h"
#include "Renderer.h"

#include "Image/Image.h"
#include "Text/Text.h"

// コンストラクタ
Renderings::Renderer::Renderer()
	: OnlyOne{ typeid(Renderer) }
	, m_modelRenderer{}
	, m_imageRenderer{}
	, m_textRenderer{}
	, m_textMeshRenderer{}
	, m_colliderRenderer{}
	, m_renderMode{}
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
	// モデル描画の初期化
	m_modelRenderer.Initialize(deviceRef, contextRef, commonStatesRef);
	// 画像描画の初期化
	m_imageRenderer.Initialize(deviceRef, contextRef, commonStatesRef);
	// 当たり判定描画の初期化
	m_colliderRenderer.Initialize(deviceRef, contextRef, commonStatesRef);
}

// 描画処理
void Renderings::Renderer::Render()
{
	// 画像のポインタリストをソート
	m_imageRenderer.SortImageRefs();
	// 画像のポインタリスト
	const auto& imageRefs = m_imageRenderer.GetImageRefs();

	// テキストの参照リストをソート
	m_textRenderer.SortTextRefs();
	// テキストの参照リスト
	const auto& textRefs = m_textRenderer.GetTextRefs();

	// 画像イテレータ
	auto itImage = imageRefs.begin();
	// テキストイテレータ
	auto itText = textRefs.begin();

	// テキストを描画したか
	bool wasDrawText = false;

	// 画像を描画
	m_imageRenderer.Begin();
	while (itImage != imageRefs.end())
	{
		// レイヤーが 0 以上になったら中断
		if ((*itImage)->GetOrderInLayer() >= 0)
		{
			break;
		}

		m_imageRenderer.Draw(*itImage);
		itImage++;
	}
	m_imageRenderer.End();
	// テキストを描画
	m_textRenderer.Begin();
	while (itText != textRefs.end())
	{
		// レイヤーが 0 以上になったら中断
		if ((*itText)->GetOrderInLayer() >= 0)
		{
			break;
		}

		m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
		itText++;
	}
	m_textRenderer.End();

	if constexpr (false)
	{
		// 描画開始
		m_imageRenderer.Begin();
		m_textRenderer.Begin();

		// どちらも描画し切るまで
		while (itImage != imageRefs.end() || itText != textRefs.end())
		{
			// 画像を描画し終わったなら
			if (itImage == imageRefs.end())
			{
				wasDrawText = true;
				m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
				itText++;
				continue;
			}
			// テキストを描画し終わったなら
			if (itText == textRefs.end())
			{
				// 一度テキストを描画したならリセット
				if (wasDrawText)
				{
					wasDrawText = false;
					m_imageRenderer.End();
					m_textRenderer.End();
					m_imageRenderer.Begin();
					m_textRenderer.Begin();
				}

				m_imageRenderer.Draw(*itImage);
				itImage++;
				continue;
			}

			// 画像の描画
			if ((*itImage)->GetOrderInLayer() <= (*itText)->GetOrderInLayer())
			{
				// レイヤーが 0 以上になったら中断
				if ((*itImage)->GetOrderInLayer() >= 0)
				{
					break;
				}

				// 一度テキストを描画したならリセット
				if (wasDrawText)
				{
					wasDrawText = false;
					m_imageRenderer.End();
					m_textRenderer.End();
					m_imageRenderer.Begin();
					m_textRenderer.Begin();
				}

				m_imageRenderer.Draw(*itImage);
				itImage++;
				continue;
			}
			// テキストの描画
			else
			{
				// レイヤーが 0 以上になったら中断
				if ((*itText)->GetOrderInLayer() >= 0)
				{
					break;
				}

				wasDrawText = true;
				m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
				itText++;
				continue;
			}
		}

		// 描画終了
		m_imageRenderer.End();
		m_textRenderer.End();
	}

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
	m_imageRenderer.Begin();
	while (itImage != imageRefs.end())
	{
		m_imageRenderer.Draw(*itImage);
		itImage++;
	}
	m_imageRenderer.End();
	// テキストを描画
	m_textRenderer.Begin();
	while (itText != textRefs.end())
	{
		m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
		itText++;
	}
	m_textRenderer.End();

	if constexpr (false)
	{
		// 描画開始
		m_imageRenderer.Begin();
		m_textRenderer.Begin();

		// どちらも描画し切るまで
		while (itImage != imageRefs.end() || itText != textRefs.end())
		{
			// 画像を描画し終わったなら
			if (itImage == imageRefs.end())
			{
				wasDrawText = true;
				m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
				itText++;
				continue;
			}
			// テキストを描画し終わったなら
			if (itText == textRefs.end())
			{
				// 一度テキストを描画したならリセット
				if (wasDrawText)
				{
					wasDrawText = false;
					m_imageRenderer.End();
					m_textRenderer.End();
					m_imageRenderer.Begin();
					m_textRenderer.Begin();
				}

				m_imageRenderer.Draw(*itImage);
				itImage++;
				continue;
			}

			// 画像の描画
			if ((*itImage)->GetOrderInLayer() <= (*itText)->GetOrderInLayer())
			{
				// 一度テキストを描画したならリセット
				if (wasDrawText)
				{
					wasDrawText = false;
					m_imageRenderer.End();
					m_textRenderer.End();
					m_imageRenderer.Begin();
					m_textRenderer.Begin();
				}

				m_imageRenderer.Draw(*itImage);
				itImage++;
				continue;
			}
			// テキストの描画
			else
			{
				wasDrawText = true;
				m_textRenderer.Draw(*itText, m_renderMode != RenderMode::Model);
				itText++;
				continue;
			}
		}

		// 描画終了
		m_imageRenderer.End();
		m_textRenderer.End();
	}
}

// 描画モードを返る
void Renderings::Renderer::ChangeRenderMode()
{
	m_renderMode = static_cast<RenderMode>((static_cast<int>(m_renderMode) + 1) % static_cast<int>(RenderMode::Length));
}
