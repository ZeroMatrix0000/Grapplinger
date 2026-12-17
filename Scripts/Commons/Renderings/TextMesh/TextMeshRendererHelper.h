/*
 * FileName:     TextMeshRendererHelper.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/17
 *
 * テキストメッシュ描画のヘルパー関数群
 */

#pragma once

#include "TextMesh.h"
#include "Font.h"
#include "TaggedString.h"
#include "Scripts/Commons/Systems/OnlyOne.h"

namespace Components
{
	class RectTransform;
}

namespace Renderings
{
	class TextMeshRenderer;

	// テキストメッシュ描画のヘルパー関数群
	class TextMeshRendererHelper : public Systems::OnlyOne
	{

	public:


		/* 構造体 */

		// 各文字の情報
		struct CharacterDesc
		{
			// グリフのポインタ
			const Font::Glyph* pGlyph{};
			// グリフの描画位置
			Math::Vector2 position{};
			// フォントサイズ
			float fontSize{};
			// フォントの色
			Math::Color fontColor{ DirectX::Colors::White };

			// 改行文字かどうか
			bool isLineBreak{};
		};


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
		void GetGlyphs
		(
			const std::wstring& text,
			Ref<const Font> font,
			Ref<std::vector<CharacterDesc>> characterDescsRef
		);

		// 描画位置を計算
		void CalcPositions
		(
			Ref<const Font> font,
			float fontSize,
			TextMesh::TextAlignment textAlignment,
			TextMesh::ParagraphAlignment paragraphAlignment,
			float lineSpace,
			const Math::Rect& rect,
			Utility::AlignmentPoint pivot,
			const Math::Vector2& vx,
			const Math::Vector2& vy,
			Ref<std::vector<CharacterDesc>> characterDescsRef
		);

		// フォントの色を計算
		void CalcFontColors
		(
			const Math::Color& fontColor,
			const std::vector<TaggedString::ColorDesc>& colorDescList,
			Ref<std::vector<CharacterDesc>> characterDescsRef
		);

		// ルビを計算
		void CalcRubys
		(
			Ref<const TextMesh> textMeshRef,
			Ref<const Font> font,
			float fontSize,
			const Math::Color& fontColor,
			const Math::Vector2& vx,
			const Math::Vector2& vy,
			Ref<std::vector<std::vector<CharacterDesc>>> characterDescsRef
		);

		// 描画
		void Draw
		(
			const std::vector<std::vector<CharacterDesc>>& characterDescs,
			Ref<const Font> font,
			float angleRad,
			const Math::Vector2& vx,
			const Math::Vector2& vy,
			Ref<DirectX::SpriteBatch> spriteBatchRef,
			std::optional<Math::Color> fontColor = std::nullopt
		);


	private:


		/* メンバ変数 */

		// テキストメッシュ描画
		Ref<TextMeshRenderer> m_renderer;

	};
}
