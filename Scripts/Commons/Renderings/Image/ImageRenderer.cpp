/*
 * FileName:     ImageRenderer.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * 画像描画
 */

#include "Pch.h"
#include "ImageRenderer.h"

#include "ImageSource.h"
#include "../Shader/PixelShader.h"
#include "Image.h"
#include "../Canvas.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Components/RectTransform.h"
#include "Scripts/Commons/Systems/IErrorMessage.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
Renderings::ImageRenderer::ImageRenderer()
	: IImageRenderer{}
	, m_imageRefs{}
	, m_pPixelShader{}
{
}

// 描画処理
void Renderings::ImageRenderer::Draw(Ref<const Image> imageRef, Ref<ID3D11DeviceContext4> contextRef, Ref<DirectX::SpriteBatch> spriteBatchRef)
{
	// 所有者
	Ref owner = imageRef->GetConstOwner();
	if (owner == imageRef->GetNullGameObject().Const())
	{
		return;
	}

	// 画像ソース
	Ref<const ImageSource> imageSource = imageRef->GetImageSource();
	if (!imageSource->IsInitialized())
	{
		// エラーメッセージを追加
		Systems::IErrorMessage::GetInstance()->AddMessage(Utility::FormatWString
		(
			L"ImageSource が設定されていません。 | name: %s",
			Utility::string2wstring(imageRef->GetConstOwner()->GetName()).c_str()
		));
		return;
	}

	// 画像の所有者の2Dトランスフォーム
	Ref transformRef = imageRef->GetConstTransformRef();
	if (transformRef == imageRef->GetConstOwner()->GetNullComponent<RectTransform>().Const())
	{
		// エラーメッセージを追加
		Systems::IErrorMessage::GetInstance()->AddMessage(Utility::FormatWString
		(
			L"RectTransform コンポーネントが見つかりません。 | name: %s",
			Utility::string2wstring(imageRef->GetConstOwner()->GetName()).c_str()
		));
		return;
	}

	// 画像が映るキャンバス
	Ref canvasRef = imageRef->GetCanvasRef();
	if (canvasRef == imageRef->GetConstOwner()->GetNullComponent<Renderings::Canvas>().Const())
	{
		// エラーメッセージを追加
		Systems::IErrorMessage::GetInstance()->AddMessage(Utility::FormatWString
		(
			L"Canvas が設定されていません。 | %s",
			Utility::string2wstring(imageRef->GetConstOwner()->GetName()).c_str()
		));
		return;
	}

	// テクスチャの詳細
	D3D11_TEXTURE2D_DESC textureDesc;
	imageSource->GetTextureRef()->GetDesc(&textureDesc);

	// キャンバスの表示倍率
	float canvasRatio = canvasRef->GetRatio();

	// 長方形をキャンバス情報とピボットとアンカーに沿って移動
	Math::Rect rect = AdjustRect
	(
		canvasRef->GetSize(),
		canvasRatio,
		transformRef->GetRect(),
		transformRef->GetPivot(),
		transformRef->GetAnchor()
	);

	// 角度
	float angleRad = Math::Deg2Rad(transformRef->GetAngle());

	// 原点
	Math::Vector2 origin = rect.position;
	// 移動量
	Math::Vector2 displacement = Math::Vector2::Zero;
	switch (transformRef->GetPivot())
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
	origin -= displacement.x * Math::Vector2{ Math::Cos(angleRad), Math::Sin(angleRad) } + displacement.y * Math::Vector2{ -Math::Sin(angleRad), Math::Cos(angleRad) };

	// ピクセルシェーダ
	Ref<const Renderings::PixelShader> pixelShader = imageRef->GetPixelShader();

	if (pixelShader->IsInitialized())
	{
		// ピクセルシェーダを設定
		contextRef->PSSetShader(pixelShader->GetD3DShaderRef().Get(), nullptr, 0);
		// 定数バッファを設定
		pixelShader->SetConstantBuffer(0, contextRef);
	}

	// テクスチャ情報
	D3D11_TEXTURE2D_DESC desc{};
	imageSource->GetTextureRef()->GetDesc(&desc);
	// テクスチャサイズ
	Math::Vector2 size{ static_cast<float>(desc.Width), static_cast<float>(desc.Height) };

	spriteBatchRef->Draw
	(
		imageSource->GetShaderResourceViewRef().Get(),
		origin,
		nullptr,
		imageRef->GetColor(),
		angleRad,
		size / 2.0f,
		rect.size / size
	);

	if (pixelShader->IsInitialized())
	{
		// ピクセルシェーダをデフォルトに戻す
		contextRef->PSSetShader(m_pPixelShader->GetD3DShaderRef().Get(), nullptr, 0);
	}
}

// 画像のポインタを追加
void Renderings::ImageRenderer::AddImageRef(Ref<const Image> imageRef)
{
	m_imageRefs.push_back(imageRef);
}

// 画像のポインタを削除
void Renderings::ImageRenderer::RemoveImageRef(Ref<const Image> imageRef)
{
	auto it = std::ranges::find(m_imageRefs, imageRef);
	if (it != m_imageRefs.end())
	{
		m_imageRefs.erase(it);
	}
}

// 画像の大きさを取得
Math::Vector2 Renderings::ImageRenderer::GetImageSize(Ref<const Image> imageRef) const
{
	// 画像ソース
	Ref<const ImageSource> imageSource = imageRef->GetImageSource();
	if (!imageSource->IsInitialized())
	{
		// エラーメッセージを追加
		Systems::IErrorMessage::GetInstance()->AddMessage(Utility::FormatWString
		(
			L"ImageSource が設定されていません。 | %s",
			Utility::string2wstring(imageRef->GetConstOwner()->GetName()).c_str()
		));
		return Math::Vector2::Zero;
	}

	// テクスチャの詳細
	D3D11_TEXTURE2D_DESC textureDesc;
	imageSource->GetTextureRef()->GetDesc(&textureDesc);

	return Math::Vector2
	{
		static_cast<float>(textureDesc.Width),
		static_cast<float>(textureDesc.Height)
	};
}

// 画像のポインタリストのソート
void Renderings::ImageRenderer::SortImageRefs()
{
	// レイヤー順にソート
	std::ranges::sort(m_imageRefs, [](Ref<const Image> ref1, Ref<const Image> ref2) {return ref1->GetOrderInLayer() < ref2->GetOrderInLayer(); });
}

// 長方形をキャンバス情報とピボットとアンカーに沿って移動
Math::Rect Renderings::ImageRenderer::AdjustRect(const Math::Vector2& canvasSize, float canvasRatio, const Math::Rect& rect, Utility::AlignmentPoint pivot, Utility::AlignmentPoint anchor)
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
