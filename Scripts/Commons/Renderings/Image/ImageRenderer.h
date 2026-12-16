/*
 * FileName:     ImageRenderer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * 画像描画
 */

#pragma once

#include "IImageRenderer.h"

namespace Systems
{
	class IResources;
}

namespace Renderings
{
	class PixelShader;

	// 画像描画
	class ImageRenderer : public IImageRenderer
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		ImageRenderer();

		// 描画処理
		void Draw(Ref<const Image> imageRef, Ref<ID3D11DeviceContext4> contextRef, Ref<DirectX::SpriteBatch> spriteBatchRef);

		// 画像の参照を追加
		void AddImageRef(Ref<const Image> imageRef) override;
		// 画像の参照を削除
		void RemoveImageRef(Ref<const Image> imageRef) override;

		// 画像の大きさを取得
		Math::Vector2 GetImageSize(Ref<const Image> imageRef) const override;

		// ピクセルシェーダを設定
		void SetPixelShader(Ref<const PixelShader> pixelShader) { m_pPixelShader = pixelShader.Get(); }

		// 画像の参照リストのソート
		void SortImageRefs();

		// 画像の参照リストを取得
		const std::vector<Ref<const Image>> GetImageRefs() const { return m_imageRefs; }


	private:


		/* メンバ関数 */

		// 長方形をキャンバス情報とピボットとアンカーに沿って移動
		Math::Rect AdjustRect
		(
			const Math::Vector2& canvasSize,
			float canvasRatio,
			const Math::Rect& rect,
			Utility::AlignmentPoint pivot,
			Utility::AlignmentPoint anchor
		);


		/* メンバ変数 */

		// 画像の参照リスト
		std::vector<Ref<const Image>> m_imageRefs;

		// ピクセルシェーダのポインタ
		const PixelShader* m_pPixelShader;

	};
}
