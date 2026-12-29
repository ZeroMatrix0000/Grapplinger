/*
 * FileName:     TextMesh.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * テキストメッシュ
 */

#pragma once

#include "TaggedString.h"
#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class RectTransform;
}
namespace Systems
{
	class IResources;
}

namespace Renderings
{
	class Canvas;
	class Font;
	class ITextMeshRenderer;

	// テキストメッシュ
	class TextMesh : public Component
	{

	public:


		/* 構造体 */

		// テキスト揃え
		enum class TextAlignment
		{
			Left,
			Center,
			Right
		};

		// 段落揃え
		enum class ParagraphAlignment
		{
			Top,
			Middle,
			Bottom
		};


		/* メンバ関数 */

		// コンストラクタ
		TextMesh(const ComponentDesc& desc, Ref<ITextMeshRenderer> iTextMeshRenderer, Ref<Systems::IResources> iResources);
		// デストラクタ
		~TextMesh();

		// 初期値を設定
		void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
		// 初期化処理
		void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

		// 文字列を設定
		void SetStr(const std::wstring& str) { m_str.SetStr(str); }
		// 文字列を取得
		const std::wstring& GetStr() const { return m_str.GetStr(); }
		// タグ付き文字列を取得
		const TaggedString& GetTaggedString(ITextMeshRenderer&) const { return m_str; }

		// フォントを取得
		Ref<const Font> GetFont() const { return m_font; }
		// フォントサイズを設定
		void SetFontSize(float fontSize) { m_fontSize = fontSize; }
		// フォントサイズを取得
		float GetFontSize() const { return m_fontSize; }
		// フォント色を設定
		void SetFontColor(const Math::Color& color) { m_fontColor = color; }
		// フォント色の不透明度を設定
		void SetFontAlpha(float alpha) { m_fontColor.w = alpha; }
		// 色を取得
		Math::Color GetFontColor() const { return m_fontColor; }

		// テキスト配置を取得
		TextAlignment GetTextAlignment() const { return m_textAlignment; }
		// 段落配置を取得
		ParagraphAlignment GetParagraphAlignment() const { return m_paragraphAlignment; }

		// 行間を取得
		float GetLineSpace() const { return m_lineSpace; }

		// アウトラインの割合を取得
		float GetOutlineRatio() const { return m_outlineRatio; }
		// アウトライン色を設定
		void SetOutlineColor(const Math::Color& color) { m_outlineColor = color; }
		// 不透明度を設定
		void SetOutlineAlpha(float alpha) { m_outlineColor.w = alpha; }
		// アウトライン色を取得
		Math::Color GetOutlineColor() const { return m_outlineColor; }

		// レイヤー順を取得
		int GetOrderInLayer() const { return m_orderInLayer; }

		// トランスフォームの参照を取得
		Ref<const RectTransform> GetTransformRef() const { return m_transformRef; }
		// キャンバスの参照を設定
		void SetCanvasRef(Ref<const Canvas> canvasRef) { m_canvasRef = canvasRef; }
		// キャンバスの参照を取得
		Ref<const Canvas> GetCanvasRef() const { return m_canvasRef; }


	private:


		/* メンバ変数 */

		// 文字列
		TaggedString m_str;

		// フォント
		Ref<const Font> m_font;
		// フォントサイズ
		float m_fontSize;
		// 色
		Math::Color m_fontColor;

		// テキスト配置
		TextAlignment m_textAlignment;
		// 段落配置
		ParagraphAlignment m_paragraphAlignment;

		// 行間
		float m_lineSpace;

		// アウトラインの割合
		float m_outlineRatio;
		// アウトライン色
		Math::Color m_outlineColor;

		// レイヤー順
		int m_orderInLayer;

		// トランスフォームの参照
		Ref<const RectTransform> m_transformRef;
		// キャンバスの参照
		Ref<const Canvas> m_canvasRef;

		// テキスト描画インタフェースの参照
		Ref<ITextMeshRenderer> m_iTextMeshRenderer;

		// リソース管理
		const Ref<Systems::IResources> m_iResources;

	};
}
