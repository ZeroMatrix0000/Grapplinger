/*
 * FileName:     Resources.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * リソース管理
 */

#pragma once

#include "IResources.h"
#include "../Renderings/Model3D/Model3DSource.h"
#include "../Renderings/Image/ImageSource.h"
#include "../Renderings/Shader/VertexShader.h"
#include "../Renderings/Shader/PixelShader.h"
#include "../Renderings/TextMesh/Font.h"

namespace Renderings
{
	class InstancingEffectFactory;
}

namespace Systems
{
	// リソース管理
	class Resources : public IResources
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		Resources();

		// モデルを読み込む
		void LoadModelSources(const std::wstring& directoryPath, Ref<ID3D11Device5> deviceRef, Ref<Renderings::InstancingEffectFactory> fxRef);
		// 画像を読み込む
		void LoadImageSources(const std::wstring& directoryPath, Ref<ID3D11Device5> deviceRef);
		// Jsonを読み込む
		void LoadJsons(const std::wstring& directoryPath);
		// Jsonを文字列から追加
		void AddJsonFromStr(const std::string& jsonName, const std::string& str);
		// メッシュを読み込む
		void LoadMeshes(const std::wstring& directoryPath);
		// 頂点シェーダを読み込む
		void LoadVertexShaders(const std::wstring& directoryPath, Ref<ID3D11Device5> deviceRef);
		// ピクセルシェーダを読み込む
		void LoadPixelShaders(const std::wstring& directoryPath, Ref<ID3D11Device5> deviceRef);
		// フォントを読み込む
		void LoadFonts(const std::wstring& directoryPath, Ref<ID3D11Device5> deviceRef);

		// モデルの取得
		Ref<const Renderings::Model3DSource> GetModelSource(const std::string& modelName)   override;
		// 画像の取得
		Ref<const Renderings::ImageSource>   GetImageSource(const std::string& imageName)   override;
		// Jsonの取得
		Ref<const nlohmann::ordered_json>    GetJson(const std::string& jsonName)           override;
		// メッシュの取得
		Ref<const Mesh>                      GetMesh(const std::string& meshName)           override;
		// 頂点シェーダの取得
		Ref<const Renderings::VertexShader>  GetVertexShader(const std::string& shaderName) override;
		// ピクセルシェーダの取得
		Ref<const Renderings::PixelShader>   GetPixelShader(const std::string& shaderName)  override;
		// フォントの取得
		Ref<const Renderings::Font>          GetFont(const std::string& fontName)           override;

		// モデルの取得
		Ref<const Renderings::Model3DSource> GetNullModelSource()  override { return Ref{ m_nullModelSource }.Const(); }
		// 画像の取得
		Ref<const Renderings::ImageSource>   GetNullImageSource()  override { return Ref{ m_nullImageSource }.Const(); }
		// Jsonの取得
		Ref<const nlohmann::ordered_json>    GetNullJson()         override { return Ref{ m_nullJson }.Const(); }
		// メッシュの取得
		Ref<const Mesh>                      GetNullMesh()         override { return Ref{ m_nullMesh }.Const(); }
		// 頂点シェーダの取得
		Ref<const Renderings::VertexShader>  GetNullVertexShader() override { return Ref{ m_nullVertexShader }.Const(); }
		// ピクセルシェーダの取得
		Ref<const Renderings::PixelShader>   GetNullPixelShader()  override { return Ref{ m_nullPixelShader }.Const(); }
		// フォントの取得
		Ref<const Renderings::Font>          GetNullFont()         override { return Ref{ m_nullFont }.Const(); }
		

		// モデルの取得
		Ref<Renderings::Model3DSource> GetEditableModelSource(const std::string& modelName);
		// 画像の取得
		Ref<Renderings::ImageSource>   GetEditableImageSource(const std::string& imageName);
		// Jsonの取得
		Ref<nlohmann::ordered_json>    GetEditableJson(const std::string& jsonName);
		// メッシュの取得
		Ref<Mesh>                      GetEditableMesh(const std::string& meshName);
		// 頂点シェーダの取得
		Ref<Renderings::VertexShader>  GetEditableVertexShader(const std::string& shaderName);
		// ピクセルシェーダの取得
		Ref<Renderings::PixelShader>   GetEditablePixelShader(const std::string& shaderName);
		// フォントの取得
		Ref<Renderings::Font>          GetEditableFont(const std::string& fontName);


	private:

		/* メンバ関数 */


		/* メンバ変数 */

		// モデルソースリスト
		std::unordered_map<std::string, Renderings::Model3DSource> m_modelSources;
		// 画像ソースリスト
		std::unordered_map<std::string, Renderings::ImageSource> m_imageSources;
		// Jsonリスト
		std::unordered_map<std::string, nlohmann::ordered_json> m_jsons;
		// メッシュリスト
		std::unordered_map<std::string, Mesh> m_meshes;
		// 頂点シェーダリスト
		std::unordered_map<std::string, Renderings::VertexShader> m_vertexShaders;
		// ピクセルシェーダリスト
		std::unordered_map<std::string, Renderings::PixelShader> m_pixelShaders;
		// フォントリスト
		std::unordered_map<std::string, Renderings::Font> m_fonts;

		// モデルソース
		Renderings::Model3DSource m_nullModelSource;
		// 画像ソース
		Renderings::ImageSource m_nullImageSource;
		// Json
		nlohmann::ordered_json m_nullJson;
		// メッシュ
		Mesh m_nullMesh;
		// 頂点シェーダ
		Renderings::VertexShader m_nullVertexShader;
		// ピクセルシェーダ
		Renderings::PixelShader m_nullPixelShader;
		// フォント
		Renderings::Font m_nullFont;

	};
}
