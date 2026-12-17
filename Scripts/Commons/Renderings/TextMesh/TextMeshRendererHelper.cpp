/*
 * FileName:     TextMeshRendererHelper.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/17
 *
 * テキストメッシュ描画のヘルパー関数群
 */

#include "Pch.h"
#include "TextMeshRendererHelper.h"

#include "TextMesh.h"
#include "TextMeshRenderer.h"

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
void Renderings::TextMeshRendererHelper::GetGlyphs
(
	const std::wstring& text,
	Ref<const Font> font,
	Ref<std::vector<CharacterDesc>> characterDescsRef
)
{
	for (size_t i = 0; i < text.size(); i++)
	{
		// 改行
		if (text.at(i) == L'\n')
		{
			characterDescsRef->at(i).isLineBreak = true;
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

		characterDescsRef->at(i).pGlyph = font->GetPGlyph(codePoint);
	}
}

// 描画位置を計算
void Renderings::TextMeshRendererHelper::CalcPositions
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
	
	// 改行回数
	size_t lineBreakCount = std::ranges::count_if(characterDescsRef.GetValue(), [](const CharacterDesc& desc) { return desc.isLineBreak; });

	// 現在位置
	Math::Vector2 current{};
	// 初期位置のy座標をずらす
	switch (paragraphAlignment)
	{
	case TextMesh::ParagraphAlignment::Top:
		current.y = -rect.size.y / 2.0f;
		current.y += static_cast<float>(font->GetAscent()) / font->GetUnitsPerEm() * fontSize;
		break;
	case TextMesh::ParagraphAlignment::Middle:
		current.y += ((font->GetAscent() - font->GetDescent()) / 2.0f / font->GetUnitsPerEm() - lineBreakCount / 2.0f * lineSpace) * fontSize;
		break;
	case TextMesh::ParagraphAlignment::Bottom:
		current.y = rect.size.y / 2.0f;
		current.y += (-static_cast<float>(font->GetDescent()) / font->GetUnitsPerEm() - lineBreakCount * lineSpace) * fontSize;
		break;
	default:
		break;
	}

	// 文字数
	size_t count = characterDescsRef->size();
	for (size_t index = 0; index < count; index++)
	{
		// 移動量の合計
		int advanceSum = 0;
		// 改行したらストップ
		for (size_t i = index; i < count && !characterDescsRef->at(i).isLineBreak; i++)
		{
			const auto* pGlyph = characterDescsRef->at(i).pGlyph;
			if (pGlyph)
			{
				advanceSum += pGlyph->advance;
			}
		}
		// 文字列の幅
		float width = advanceSum * fontSize / font->GetUnitsPerEm();

		// 初期位置のx座標をずらす
		switch (textAlignment)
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

		// 改行したらストップ
		while (index < count && !characterDescsRef->at(index).isLineBreak)
		{
			auto& characerDesc = characterDescsRef->at(index);
			characerDesc.position = origin + current.x * vx + current.y * vy;

			const auto* pGlyph = characterDescsRef->at(index).pGlyph;
			// 右にずらす
			if (pGlyph)
			{
				current.x += pGlyph->advance * fontSize / font->GetUnitsPerEm();
			}
			index++;
		}

		// 改行
		if (index < count)
		{
			characterDescsRef->at(index).position = origin + current.x * vx + current.y * vy;
		}
		current.y += lineSpace * fontSize;
	}
}

// フォントの色を計算
void Renderings::TextMeshRendererHelper::CalcFontColors
(
	const Math::Color& fontColor,
	const std::vector<TaggedString::ColorDesc>& colorDescList,
	Ref<std::vector<CharacterDesc>> characterDescsRef
)
{
	for (auto& characterDesc : characterDescsRef.GetValue())
	{
		characterDesc.fontColor = fontColor;
	}

	for (const auto& desc : colorDescList)
	{
		for (size_t i = desc.beginIndex; i < desc.beginIndex + desc.length && i < characterDescsRef->size(); i++)
		{
			characterDescsRef->at(i).fontColor = desc.color;
		}
	}
}

// ルビを計算
void Renderings::TextMeshRendererHelper::CalcRubys
(
	Ref<const TextMesh> textMeshRef,
	Ref<const Font> font,
	float fontSize,
	const Math::Color& fontColor,
	const Math::Vector2& vx,
	const Math::Vector2& vy,
	Ref<std::vector<std::vector<CharacterDesc>>> characterDescsRef
)
{
	for (const auto& rubyDesc : textMeshRef->GetTaggedString(m_renderer.GetValue()).GetRubyDescList())
	{
		const std::vector<CharacterDesc>& mainDescs = characterDescsRef->front();

		// 描画位置
		Math::Rect rect{};
		if (rubyDesc.beginIndex + rubyDesc.length < mainDescs.size())
		{
			const auto& desc1 = mainDescs.at(rubyDesc.beginIndex);
			const auto& desc2 = mainDescs.at(rubyDesc.beginIndex + rubyDesc.length);
			rect.position = (desc1.position + desc2.position) / 2.0;
		}
		else
		{
			const auto& desc1 = mainDescs.at(rubyDesc.beginIndex);
			const auto& desc2 = mainDescs.at(rubyDesc.beginIndex + rubyDesc.length - 1);
			Math::Vector2 advance = desc2.pGlyph ? desc2.pGlyph->advance * fontSize / font->GetUnitsPerEm() * vx : Math::Vector2::Zero;
			rect.position = (desc1.position + desc2.position + advance) / 2.0;
		}

		rect.position -= font->GetAscent() * fontSize / font->GetUnitsPerEm() * 0.8f * vy;

		// 描画する文字列
		const std::wstring& str = rubyDesc.text;

		auto& characterDescs = characterDescsRef->emplace_back();
		characterDescs.resize(str.size());
		for (auto& desc : characterDescs)
		{
			desc.fontSize = fontSize * 0.45f;
		}

		rect.size.x = fontSize * str.size();
		rect.size.y = fontSize;
		rect.position.y -= fontSize / 2.0f;

		// グリフを取得
		GetGlyphs(str, font, Ref{ characterDescs });

		// 描画位置を計算
		CalcPositions
		(
			font,
			fontSize * 0.45f,
			TextMesh::TextAlignment::Center,
			TextMesh::ParagraphAlignment::Bottom,
			1.0,
			rect,
			Utility::AlignmentPoint::BottomCenter,
			vx,
			vy,
			Ref{ characterDescs }
		);

		for (auto& desc : characterDescs)
		{
			desc.fontColor = fontColor;
		}
		// 色を設定
		for (const auto& colorDesc : textMeshRef->GetTaggedString(m_renderer.GetValue()).GetColorDescList())
		{
			if (rubyDesc.beginIndex >= colorDesc.beginIndex && rubyDesc.beginIndex <= colorDesc.beginIndex + colorDesc.length)
			{
				for (auto& desc : characterDescs)
				{
					desc.fontColor = colorDesc.color;
				}
			}
		}
	}
}

// 描画
void Renderings::TextMeshRendererHelper::Draw
(
	const std::vector<std::vector<CharacterDesc>>& characterDescs,
	Ref<const Font> font,
	float angleRad,
	const Math::Vector2& vx,
	const Math::Vector2& vy,
	Ref<DirectX::SpriteBatch> spriteBatchRef,
	std::optional<Math::Color> fontColor
)
{
	for (const auto& descs : characterDescs)
	{
		for (const auto& desc : descs)
		{
			// グリフがなければスキップ
			if (!desc.pGlyph)
			{
				continue;
			}

			spriteBatchRef->Draw
			(
				font->GetShaderResourceViewRef().Get(),
				desc.position,
				&desc.pGlyph->bounds,
				fontColor ? fontColor.value() : desc.fontColor,
				angleRad,
				desc.pGlyph->origin,
				desc.fontSize / font->GetDefaultFontSize()
			);
		}
	}
}
