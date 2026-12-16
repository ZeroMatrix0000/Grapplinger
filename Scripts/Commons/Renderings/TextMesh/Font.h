/*
 * FileName:     Font.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ
 */

#pragma once

namespace Renderings
{
	// フォント
	class Font
	{

	public:


		/* 構造体 */

		// グリフ情報
		struct Glyph
		{
			// 移動幅
			int advance{};
			// 配置矩形
			RECT bounds{};
			// 原点
			Math::Vector2Int origin{};
		};


		/* メンバ関数 */

		// コンストラクタ
		Font();

		// 初期化処理
		void Initialize(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef);

		// 初期化済みかどうかを取得
		bool IsInitialized() const { return m_shaderResourceView.Get() && m_texture.Get(); }

		// デフォルトフォントサイズを取得
		float GetDefaultFontSize() const { return m_defaultFontSize; }
		// 1em の単位を取得
		int GetUnitsPerEm() const { return m_unitsPerEm; }
		// 上位置を取得
		int GetAscent() const { return m_ascent; }
		// 下位置を取得
		int GetDescent() const { return m_descent; }
		// グリフのポインタを取得
		const Glyph* GetPGlyph(int codePoint) const;

		// シェーダーリソースビューの参照を取得
		Ref<ID3D11ShaderResourceView> GetShaderResourceViewRef() const { return Ref{ *m_shaderResourceView.Get() }; }
		// テクスチャの参照を取得
		Ref<ID3D11Texture2D> GetTextureRef() const { return Ref{ *m_texture.Get() }; }


		/* 静的関数 */

		// 生成
		static Font Create(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef);


	private:


		/* メンバ変数 */

		// デフォルトフォントサイズ
		float m_defaultFontSize;
		// 1em の単位
		int m_unitsPerEm;
		// 上位置
		int m_ascent;
		// 下位置
		int m_descent;
		// グリフ情報
		std::unordered_map<int, Glyph> m_glyphs;

		// シェーダーリソースビュー
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_shaderResourceView;
		// テクスチャ
		Microsoft::WRL::ComPtr<ID3D11Texture2D> m_texture;

	};
}