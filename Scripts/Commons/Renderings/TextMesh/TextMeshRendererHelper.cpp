/*
 * FileName:     TextMeshRendererHelper.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ描画のヘルパー関数群
 */

#include "Pch.h"
#include "TextMeshRendererHelper.h"

#include "TextMesh.h"

// コンストラクタ
Renderings::TextMeshRendererHelper::TextMeshRendererHelper(Ref<TextMeshRenderer> renderer)
	: Systems::OnlyOne{ typeid(TextMeshRendererHelper) }
	, m_renderer{ renderer }
{
}

// 長方形をキャンバス情報とピボットとアンカーに沿って移動
Math::Rect Renderings::TextMeshRendererHelper::AdjustRect
(
	const Math::Vector2& canvasSize,
	float canvasRatio,
	const Math::Rect& rect,
	Utility::AlignmentPoint pivot,
	Utility::AlignmentPoint anchor
)
{
	Math::Rect newRect = rect;

	// ピボットに合わせて長方形を移動
	switch (pivot)
	{
	case Utility::AlignmentPoint::TopLeft:
		newRect.position.x += newRect.size.x / 2.0f;
		newRect.position.y += newRect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::TopCenter:
		newRect.position.y += newRect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::TopRight:
		newRect.position.x -= newRect.size.x / 2.0f;
		newRect.position.y += newRect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleLeft:
		newRect.position.x += newRect.size.x / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleCenter:
		break;
	case Utility::AlignmentPoint::MiddleRight:
		newRect.position.x -= newRect.size.x / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomLeft:
		newRect.position.x += newRect.size.x / 2.0f;
		newRect.position.y -= newRect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomCenter:
		newRect.position.y -= newRect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomRight:
		newRect.position.x -= newRect.size.x / 2.0f;
		newRect.position.y -= newRect.size.y / 2.0f;
		break;
	default:
		break;
	}
	// アンカーに合わせて長方形を移動
	switch (anchor)
	{
	case Utility::AlignmentPoint::TopCenter:
		newRect.position.x += canvasSize.x / 2.0f;
		break;
	case Utility::AlignmentPoint::TopRight:
		newRect.position.x += canvasSize.x;
		break;
	case Utility::AlignmentPoint::MiddleLeft:
		newRect.position.y += canvasSize.y / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleCenter:
		newRect.position.x += canvasSize.x / 2.0f;
		newRect.position.y += canvasSize.y / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleRight:
		newRect.position.x += canvasSize.x;
		newRect.position.y += canvasSize.y / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomLeft:
		newRect.position.y += canvasSize.y;
		break;
	case Utility::AlignmentPoint::BottomCenter:
		newRect.position.x += canvasSize.x / 2.0f;
		newRect.position.y += canvasSize.y;
		break;
	case Utility::AlignmentPoint::BottomRight:
		newRect.position.x += canvasSize.x;
		newRect.position.y += canvasSize.y;
		break;
	default:
		break;
	}

	// 表示倍率を適用
	newRect.position *= canvasRatio;
	newRect.size *= canvasRatio;

	return newRect;
}

// グリフを取得
std::vector<std::vector<Ref<const Renderings::Font::Glyph>>> Renderings::TextMeshRendererHelper::GetGlyphs
(
	const std::wstring& text,
	Ref<const Font> font
)
{
	std::vector<std::vector<Ref<const Renderings::Font::Glyph>>> glyphs{};
	glyphs.emplace_back();

	for (size_t i = 0; i < text.size(); i++)
	{
		// 改行
		if (text.at(i) == L'\n')
		{
			glyphs.emplace_back();
			continue;
		}

		int codePoint = text.at(i);

		// 上位サロゲート
		if (0xD800 <= codePoint && codePoint <= 0xDBFF)
		{
			if (i + 1 >= text.size())
			{
				continue;
			}

			int low = text.at(i + 1);

			// 下位サロゲート
			if (0xDC00 <= low && low <= 0xDFFF)
			{
				codePoint = 0x10000 + ((codePoint - 0xD800) << 10) + (low - 0xDC00);
				i++;
			}
			else
			{
				continue;
			}
		}
		else if (0xDC00 <= codePoint && codePoint <= 0xDFFF)
		{
			continue;
		}

		const auto* pGlyph = font->GetPGlyph(codePoint);
		if (pGlyph)
		{
			glyphs.back().push_back(Ref{ *pGlyph });
		}
	}

	return glyphs;
}

// 行ごとの開始位置を計算
std::vector<Math::Vector2> Renderings::TextMeshRendererHelper::CalcBasePositions
(
	const std::vector<std::vector<Ref<const Font::Glyph>>>& glyphs,
	Ref<const TextMesh> textMesh,
	Ref<const Font> font,
	float fontSize,
	const Math::Rect& rect,
	Utility::AlignmentPoint pivot,
	const Math::Vector2& vx,
	const Math::Vector2& vy
)
{
	// 原点
	Math::Vector2 origin = rect.position;
	// 移動量
	Math::Vector2 displacement = Math::Vector2::Zero;
	switch (pivot)
	{
	case Utility::AlignmentPoint::TopLeft:
		displacement.x -= rect.size.x / 2.0f;
		displacement.y -= rect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::TopCenter:
		displacement.y -= rect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::TopRight:
		displacement.x += rect.size.x / 2.0f;
		displacement.y -= rect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleLeft:
		displacement.x -= rect.size.x / 2.0f;
		break;
	case Utility::AlignmentPoint::MiddleCenter:
		break;
	case Utility::AlignmentPoint::MiddleRight:
		displacement.x += rect.size.x / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomLeft:
		displacement.x -= rect.size.x / 2.0f;
		displacement.y += rect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomCenter:
		displacement.y += rect.size.y / 2.0f;
		break;
	case Utility::AlignmentPoint::BottomRight:
		displacement.x += rect.size.x / 2.0f;
		displacement.y += rect.size.y / 2.0f;
		break;
	default:
		break;
	}
	origin += displacement;
	origin -= displacement.x * vx + displacement.y * vy;

	std::vector<Math::Vector2> basePositions{};
	
	// 行数
	size_t lineCount = glyphs.size();

	// 現在位置
	Math::Vector2 current{};
	switch (textMesh->GetParagraphAlignment())
	{
	case TextMesh::ParagraphAlignment::Top:
		current.y = -rect.size.y / 2.0f;
		current.y += static_cast<float>(font->GetAscent()) / font->GetUnitsPerEm() * fontSize;
		break;
	case TextMesh::ParagraphAlignment::Middle:
		current.y += ((font->GetAscent() - font->GetDescent()) / 2.0f / font->GetUnitsPerEm() - (lineCount - 1.0f) / 2.0f * textMesh->GetLineSpace()) * fontSize;
		break;
	case TextMesh::ParagraphAlignment::Bottom:
		current.y = rect.size.y / 2.0f;
		current.y += (-static_cast<float>(font->GetDescent()) / font->GetUnitsPerEm() - (lineCount - 1.0f) * textMesh->GetLineSpace()) * fontSize;
		break;
	default:
		break;
	}

	for (const auto& line : glyphs)
	{
		// 移動量の合計
		int advanceSum = 0;
		for (const auto& glyph : line)
		{
			advanceSum += glyph->advance;
		}
		// 文字列の幅
		float width = advanceSum * fontSize / font->GetUnitsPerEm();

		switch (textMesh->GetTextAlignment())
		{
		case TextMesh::TextAlignment::Left:
			current.x = -rect.size.x / 2.0f;
			break;
		case TextMesh::TextAlignment::Center:
			current.x = -width / 2.0f;
			break;
		case TextMesh::TextAlignment::Right:
			current.x = rect.size.x / 2.0f - width;
			break;
		default:
			break;
		}

		basePositions.emplace_back(origin + current.x * vx + current.y * vy);
		current.y += textMesh->GetLineSpace() * fontSize;
	}

	return basePositions;
}

// 描画
void Renderings::TextMeshRendererHelper::Draw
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
)
{
	for (size_t i = 0; i < glyphs.size(); i++)
	{
		// 描画位置
		Math::Vector2 position = basePositions[i];

		for (Ref glyph : glyphs[i])
		{
			spriteBatchRef->Draw
			(
				font->GetShaderResourceViewRef().Get(),
				position,
				&glyph->bounds,
				color,
				angleRad,
				glyph->origin,
				fontSize / font->GetDefaultFontSize()
			);
			position += static_cast<float>(glyph->advance) / font->GetUnitsPerEm() * fontSize * vx;
		}
	}
}
