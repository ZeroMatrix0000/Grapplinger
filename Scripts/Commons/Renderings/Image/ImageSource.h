/*
 * FileName:     ImageSource.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * 画像ソース
 */

#pragma once

namespace Renderings
{
	// 画像ソース
	class ImageSource
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		ImageSource();

		// 初期化処理
		void Initialize(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef);

		// シェーダーリソースビューの参照を取得
		Ref<ID3D11ShaderResourceView> GetShaderResourceViewRef() const { return Ref{ *m_shaderResourceView.Get() }; }
		// テクスチャの参照を取得
		Ref<ID3D11Texture2D> GetTextureRef() const { return Ref{ *m_texture.Get() }; }

		// 初期化済みかどうかを取得
		bool IsInitialized() const { return m_shaderResourceView.Get() && m_texture.Get(); }


		/* 静的関数 */

		// 生成
		static ImageSource Create(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef);


	private:


		/* メンバ変数 */

		// シェーダーリソースビュー
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_shaderResourceView;
		// テクスチャ
		Microsoft::WRL::ComPtr<ID3D11Texture2D>          m_texture;

	};
}
