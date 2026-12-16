/*
 * FileName:     Renderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * 描画
 */

#pragma once

#include "Model3D/Model3DRenderer.h"
#include "Image/ImageRenderer.h"
#include "Text/TextRenderer.h"
#include "TextMesh/TextMeshRenderer.h"
#include "ColliderRenderer.h"
#include "../Systems/OnlyOne.h"

namespace Systems
{
	class IResources;
}

namespace Renderings
{
	class PixelShader;

	// 描画
	class Renderer : public Systems::OnlyOne
	{

	public:


		/* 列挙型 */

		// 描画モード
		enum class RenderMode
		{
			Model,
			Both,
			Collider,
			Length
		};


		/* メンバ関数 */

		// コンストラクタ
		Renderer();

		// 初期化処理
		void Initialize
		(
			Ref<ID3D11Device5>               deviceRef,
			Ref<ID3D11DeviceContext4>        contextRef,
			Ref<const DirectX::CommonStates> commonStatesRef
		);
		// 描画処理
		void Render(Ref<ID3D11DeviceContext4> contextRef, Ref<const DirectX::CommonStates> commonStatesRef);

		// 描画モードを変更
		void ChangeRenderMode();
		// 描画モードを取得
		RenderMode GetRenderMode() const { return m_renderMode; };

		// モデル描画を取得
		Ref<Renderings::Model3DRenderer>  GetModelRenderer()    { return Ref{ m_modelRenderer }; }
		// 画像描画を取得
		Ref<Renderings::ImageRenderer>    GetImageRenderer()    { return Ref{ m_imageRenderer }; }
		// テキスト描画を取得
		Ref<Renderings::TextRenderer>     GetTextRenderer()     { return Ref{ m_textRenderer }; }
		// テキストメッシュ描画を取得
		Ref<Renderings::TextMeshRenderer> GetTextMeshRenderer() { return Ref{ m_textMeshRenderer }; }
		// 当たり判定描画を取得
		Ref<Renderings::ColliderRenderer> GetColliderRenderer() { return Ref{ m_colliderRenderer }; }


	private:


		/* メンバ変数 */

		// モデル描画
		Renderings::Model3DRenderer  m_modelRenderer;
		// 画像描画
		Renderings::ImageRenderer    m_imageRenderer;
		// テキスト描画
		Renderings::TextRenderer     m_textRenderer;
		// テキストメッシュ描画
		Renderings::TextMeshRenderer m_textMeshRenderer;
		// 当たり判定描画
		Renderings::ColliderRenderer m_colliderRenderer;

		// 描画モード
		RenderMode m_renderMode;

		// スプライトバッチ
		std::unique_ptr<DirectX::SpriteBatch> m_spriteBatch;

	};
}
