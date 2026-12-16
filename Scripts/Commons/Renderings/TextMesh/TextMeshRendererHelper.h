/*
 * FileName:     TextMeshRendererHelper.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ描画のヘルパー関数群
 */

#pragma once

#include "Font.h"
#include "Scripts/Commons/Systems/OnlyOne.h"

namespace Components
{
	class RectTransform;
}

namespace Renderings
{
	class TextMesh;
	class TextMeshRenderer;

	// テキストメッシュ描画のヘルパー関数群
	class TextMeshRendererHelper : public Systems::OnlyOne
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		TextMeshRendererHelper(Ref<TextMeshRenderer> renderer);

		// 長方形をキャンバス情報とピボットとアンカーに沿って移動
		Math::Rect AdjustRect
		(
			const Math::Vector2& canvasSize,
			float canvasRatio,
			const Math::Rect& rect,
			Utility::AlignmentPoint pivot,
			Utility::AlignmentPoint anchor
		);

		// グリフを取得
		std::vector<std::vector<Ref<const Font::Glyph>>> GetGlyphs
		(
			const std::wstring& text,
			Ref<const Font> font
		);

		// 行ごとの開始位置を計算
		std::vector<Math::Vector2> CalcBasePositions
		(
			const std::vector<std::vector<Ref<const Font::Glyph>>>& glyphs,
			Ref<const TextMesh> textMesh,
			Ref<const Font> font,
			float fontSize,
			const Math::Rect& rect,
			Utility::AlignmentPoint pivot,
			const Math::Vector2& vx,
			const Math::Vector2& vy
		);

		// 描画
		void Draw
		(
			const std::vector<std::vector<Ref<const Font::Glyph>>>& glyphs,
			const std::vector<Math::Vector2>& basePositions,
			Ref<const Font> font,
			float fontSize,
			const Math::Color& color,
			float angleRad,
			const Math::Vector2& vx,
			const Math::Vector2& vy,
			Ref<DirectX::SpriteBatch> spriteBatchRef
		);


	private:


		/* メンバ変数 */

		// テキストメッシュ描画
		Ref<TextMeshRenderer> m_renderer;

	};
}
