/*
 * FileName:     InstancingUnlit.hlsl
 * Author:       Takao Hayata
 * Last Updated: 2026/10/16
 *
 * Unlitピクセルシェーダ
 */

#include "../Header.hlsli"

// テクスチャ
Texture2D<float4> Texture : register(t0);
// サンプラー
SamplerState Sampler : register(s0);

// 環境
cbuffer Environment : register(b0)
{
	// 環境光色
	float3 AmbientColor;
	// 光の方向
	float3 LightDirection;
	// ライトの色
	float3 LightColor;
	// 目線の位置
	float3 EyePosition;
}
// マテリアル
cbuffer Material : register(b1)
{
	// 拡散反射色
	float3 DiffuseColor;
	// 放射色
	float3 EmissiveColor;
	// 鏡面反射色
	float3 SpecularColor;
	// 鏡面反射の強さ
	float SpecularPower;
}

float4 main(PSInput input) : SV_Target
{
	// テクスチャ色
	float4 textureColor = Texture.Sample(Sampler, input.texCoord);
	
	// 描画色
	float3 color = textureColor.rgb * DiffuseColor * input.color.rgb;
	
	return float4(color, textureColor.a);
}