/*
 * FileName:     ImageSource.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/10/27
 *
 * 画像ソース
 */

#include "Pch.h"
#include "ImageSource.h"

 // コンストラクタ
Renderings::ImageSource::ImageSource()
	: m_shaderResourceView{}
	, m_texture{}
{
}

// 初期化処理
void Renderings::ImageSource::Initialize(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef)
{
	// テクスチャ
	Microsoft::WRL::ComPtr<ID3D11Resource> texture;

	Utility::ThrowIfFailed(DirectX::CreateDDSTextureFromFile
	(
		deviceRef.Get(),
		filePath.c_str(),
		texture.GetAddressOf(),
		m_shaderResourceView.ReleaseAndGetAddressOf()
	));
	Utility::ThrowIfFailed(texture.As(&m_texture));
}

// 生成
Renderings::ImageSource Renderings::ImageSource::Create(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef)
{
	ImageSource image;
	image.Initialize(filePath, deviceRef);
	return image;
}
