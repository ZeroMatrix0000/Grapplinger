/*
 * FileName:     TextMeshRenderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * テキストメッシュ描画
 */

#pragma once

#include "ITextMeshRenderer.h"

namespace Renderings
{
	class TextMesh;

	// テキストメッシュ描画
	class TextMeshRenderer : public ITextMeshRenderer
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		TextMeshRenderer();

		// テキストメッシュの参照を追加
		void AddTextMeshRef(Ref<const TextMesh> textMeshRef) override;
		// テキストメッシュの参照を削除
		void RemoveTextMeshRef(Ref<const TextMesh> textMeshRef) override;

		// テキストメッシュの参照リストをソート
		void SortTextMeshRefs();


	private:


		/* メンバ変数 */

		// テキストメッシュの参照リスト
		std::vector<Ref<const TextMesh>> m_textMeshRefs;

	};
}
