/*
 * FileName:     TextMeshRenderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ描画
 */

#pragma once

#include "ITextMeshRenderer.h"
#include "TextMeshRendererHelper.h"

namespace Renderings
{
	class TextMesh;
	class PixelShader;

	// テキストメッシュ描画
	class TextMeshRenderer : public ITextMeshRenderer
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		TextMeshRenderer();

		// 描画処理
		void Draw
		(
			Ref<const TextMesh> textMeshRef,
			Ref<ID3D11DeviceContext4> contextRef,
			Ref<DirectX::SpriteBatch> spriteBatchRef,
			bool isDebug
		);

		// テキストメッシュの参照を追加
		void AddTextMeshRef(Ref<const TextMesh> textMeshRef) override;
		// テキストメッシュの参照を削除
		void RemoveTextMeshRef(Ref<const TextMesh> textMeshRef) override;

		// 通常シェーダを設定
		void SetBasicShader(Ref<const PixelShader> pixelShader) { m_pBasicShader = pixelShader.Get(); }
		// テキストメッシュシェーダを設定
		void SetTextMeshShader(Ref<const PixelShader> pixelShader) { m_pTextMeshShader = pixelShader.Get(); }

		// テキストメッシュの参照リストをソート
		void SortTextMeshRefs();

		// テキストメッシュの参照リストを取得
		const std::vector<Ref<const TextMesh>> GetTextMeshRefs() const { return m_textMeshRefs; }


	private:


		/* メンバ変数 */

		// テキストメッシュの参照リスト
		std::vector<Ref<const TextMesh>> m_textMeshRefs;

		// ヘルパー関数群
		TextMeshRendererHelper m_helper;

		// 通常シェーダのポインタ
		const PixelShader* m_pBasicShader;
		// テキストメッシュシェーダのポインタ
		const PixelShader* m_pTextMeshShader;

	};
}
