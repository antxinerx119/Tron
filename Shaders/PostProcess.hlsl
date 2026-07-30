Texture2D SceneTexture : register(t0);
SamplerState SceneSampler : register(s0);

cbuffer PostProcessBuffer : register(b0)
{
    float Brightness;
    float Contrast;
    float Saturation;
    float Padding;
};

struct VertexOutput
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD0;
};

float3 ApplySaturation(float3 color, float saturation)
{
    const float luminance = dot(
        color,
        float3(0.2126F, 0.7152F, 0.0722F)
    );

    return lerp(luminance.xxx, color, saturation);
}

float4 PSMain(VertexOutput input) : SV_TARGET
{
    float4 sceneColor = SceneTexture.Sample(
        SceneSampler,
        input.TexCoord
    );

    float3 color = sceneColor.rgb;
    color += Brightness;
    color = (color - 0.5F) * Contrast + 0.5F;
    color = ApplySaturation(color, Saturation);
    color = saturate(color);

    return float4(color, sceneColor.a);
}
