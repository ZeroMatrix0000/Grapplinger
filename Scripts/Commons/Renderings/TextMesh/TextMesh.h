/*
 * FileName:     TextMesh.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * テキストメッシュ
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Systems
{
	class IResources;
}

namespace Renderings
{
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

		// レイヤー順を取得
		int GetOrderInLayer() const { return m_orderInLayer; }


	private:


		/* メンバ変数 */

		// 文字列
		std::wstring m_str;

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

		// レイヤー順
		int m_orderInLayer;

		// テキスト描画インタフェースの参照
		Ref<ITextMeshRenderer> m_iTextMeshRenderer;

		// リソース管理
		const Ref<Systems::IResources> m_iResources;

	};
}
