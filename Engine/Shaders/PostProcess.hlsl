Texture2D SceneTexture : register(t0);
SamplerState SceneSampler : register(s0);

cbuffer PostProcessBuffer : register(b0)
{
    float Brightness;
    float Contrast;
    float Saturation;
    float Padding;
};

struct VSOutput
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD0;
};

VSOutput VSMain(uint vertexId : SV_VertexID)
{
    VSOutput output;
    float2 positions[3] = {
        float2(-1.0f, -1.0f),
        float2(-1.0f,  3.0f),
        float2( 3.0f, -1.0f)
    };
    float2 p = positions[vertexId];
    output.Position = float4(p, 0.0f, 1.0f);
    output.TexCoord = float2((p.x + 1.0f) * 0.5f, (1.0f - p.y) * 0.5f);
    return output;
}

float4 PSMain(VSOutput input) : SV_TARGET
{
    float4 c = SceneTexture.Sample(SceneSampler, input.TexCoord);
    float3 color = c.rgb + Brightness;
    color = (color - 0.5f) * Contrast + 0.5f;
    float luma = dot(color, float3(0.2126f, 0.7152f, 0.0722f));
    color = lerp(luma.xxx, color, Saturation);
    return float4(saturate(color), c.a);
}
