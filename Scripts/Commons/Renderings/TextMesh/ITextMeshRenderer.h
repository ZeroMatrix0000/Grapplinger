/*
 * FileName:     ITextMeshRenderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * テキストメッシュ描画のインタフェース
 */

#pragma once

#include "Scripts/Commons/Systems/OnlyOne.h"

namespace Renderings
{
	class TextMesh;

	// テキストメッシュ描画のインタフェース
	class ITextMeshRenderer : public Systems::OnlyOne
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		ITextMeshRenderer()
			: OnlyOne{ typeid(ITextMeshRenderer) }
		{
		}
		// デストラクタ
		virtual ~ITextMeshRenderer() = default;

		// テキストメッシュの参照を追加
		virtual void AddTextMeshRef(Ref<const TextMesh> textMeshRef) = 0;
		// テキストメッシュの参照を削除
		virtual void RemoveTextMeshRef(Ref<const TextMesh> textMeshRef) = 0;

	};
}
