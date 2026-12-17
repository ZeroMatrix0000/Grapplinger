Texture2D Texture : register(t0);
SamplerState Sampler : register(s0);

cbuffer ConstBuffer : register(b0)
{
	float OutlineRatio;
}

struct PSInput
{
	float4 Color : COLOR0;
	float2 TexCoord : TEXCOORD0;
};

float Median(float r, float g, float b)
{
	return max
	(
		min(r, g),
		min(max(r, g), b)
	);
}

float4 main(PSInput input) : SV_Target
{
	float3 color = Texture.Sample(Sampler, input.TexCoord).rgb;
	
	float d = Median(color.r, color.g, color.b);
	
	float width = fwidth(d);
	
	float base = 0.5f - saturate(OutlineRatio) / 2.0f;
	
	float alpha = smoothstep(base - width, base + width, d);
	
	return float4(input.Color.rgb, input.Color.a * alpha);
}
