/*
 * FileName:     Font.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/16
 *
 * テキストメッシュ
 */

#include "Pch.h"
#include "Font.h"

// コンストラクタ
Renderings::Font::Font()
	: m_defaultFontSize{}
	, m_unitsPerEm{}
	, m_ascent{}
	, m_descent{}
	, m_shaderResourceView{}
	, m_texture{}
	, m_glyphs{}
{
}

// 初期化処理
void Renderings::Font::Initialize(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef)
{
	std::ifstream fileStream{ filePath };
	// 開けなかったら終了
	Utility::ThrowIf(!fileStream.is_open());

	std::wstring textureFilePath = filePath.substr(0, filePath.size() - 5) + L".png";
	// テクスチャ
	Microsoft::WRL::ComPtr<ID3D11Resource> texture;
	// テクスチャを生成
	Utility::ThrowIfFailed(DirectX::CreateWICTextureFromFileEx
	(
		deviceRef.Get(),
		textureFilePath.c_str(),
		0,
		D3D11_USAGE_DEFAULT,
		D3D11_BIND_SHADER_RESOURCE,
		0,
		0,
		DirectX::WIC_LOADER_IGNORE_SRGB,
		texture.GetAddressOf(),
		m_shaderResourceView.ReleaseAndGetAddressOf()
	));
	Utility::ThrowIfFailed(texture.As(&m_texture));

	// Json
	const auto& json = nlohmann::ordered_json::parse(fileStream, nullptr, true, true);
	// デフォルトフォントサイズ
	m_defaultFontSize = json.at("FontSize").get<float>();
	// 1em の単位
	m_unitsPerEm = json.at("UnitsPerEm").get<int>();
	// 上位置
	m_ascent = json.at("Ascent").get<int>();
	// 下位置
	m_descent = json.at("Descent").get<int>();
	// グリフ
	for (const auto& glyphJson : json.at("Glyphs"))
	{
		Glyph& glyph = m_glyphs.emplace(glyphJson.at("CodePoint").get<int>(), Glyph{}).first->second;

		// 移動幅
		glyph.advance = glyphJson.at("Advance").get<int>();

		// 配置矩形
		const auto& bounds = glyphJson.at("Bounds");
		glyph.bounds.left = bounds.at("Left").get<LONG>();
		glyph.bounds.top = bounds.at("Top").get<LONG>();
		glyph.bounds.right = bounds.at("Right").get<LONG>();
		glyph.bounds.bottom = bounds.at("Bottom").get<LONG>();

		// 原点
		const auto& origin = glyphJson.at("Origin");
		glyph.origin.x = origin.at("X").get<int>();
		glyph.origin.y = origin.at("Y").get<int>();
	}

	fileStream.close();
}

// グリフのポインタを取得
const Renderings::Font::Glyph* Renderings::Font::GetPGlyph(int codePoint) const
{
	auto it = m_glyphs.find(codePoint);
	if (it == m_glyphs.end())
	{
		return nullptr;
	}

	return &it->second;
}

// 生成
Renderings::Font Renderings::Font::Create(const std::wstring& filePath, Ref<ID3D11Device5> deviceRef)
{
	Font font{};
	font.Initialize(filePath, deviceRef);
	return font;
}
